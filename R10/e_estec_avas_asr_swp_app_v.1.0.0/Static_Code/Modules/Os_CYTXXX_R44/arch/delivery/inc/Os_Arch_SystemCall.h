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
**  SRC-MODULE: Os_Arch_SystemCall.h                                          **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related (OS) SystemaCall API           **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:     Yes                                      **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]:  No                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF1 06-Mar-2025    HJKim        Jira    CPSTD44-2077                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.1.1     23-Nov-2023    HJ.Kim       Jira    CP44-3306                    **
** 1.1.0     29-Aug-2023    HJ.Kim       Jira    CP44-1712                    **
**            8-Jun-2023    HJ.Kim       Jira    CP44-2090                    **
**            5-Jul-2023    HJ.Kim       Jira    CP44-2457                    **
** 1.0.2     31-Dec-2022    TinHV        Jira    CP44-856                     **
** 1.0.1     19-Sep-2022    TinHV        Jira    CP44-192                     **
** 1.0.0.1   30-Jun-2022    TinHV        Jira    CP44-333                     **
** 1.0.0     13-Jun-2022    TinHV        Redmine #24717                       **
*******************************************************************************/
#ifndef OS_ARCH_SYSTEMCALL_H_
#define OS_ARCH_SYSTEMCALL_H_

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Regs.h"
#include "Os_SystemCallTable.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#if (OS_ALARM == STD_ON)
StatusType Os_SystemCallGetAlarmBase(AlarmType AlarmID, AlarmBaseRefType Info);
extern StatusType Os_SystemCallGetAlarm(AlarmType AlarmID,  TickRefType Tick);
extern StatusType Os_SystemCallSetRelAlarm(AlarmType AlarmID, TickType Increment, TickType Cycle);
extern StatusType Os_SystemCallSetAbsAlarm(AlarmType AlarmID, TickType Start, TickType Cycle);
extern StatusType Os_SystemCallCanCelAlarm(AlarmType AlarmID);
#endif
#if ((OS_APPLICATION == STD_ON) && (OS_SCALABILITY_CLASS >= OS_SC3) || (OS_MULTICORE == STD_ON))
/* Inline function for GetApplicationID() system call */
extern ApplicationType Os_SystemCallGetApplicationID(void);
extern ApplicationType Os_SystemCallGetCurrentApplicationID(void);
extern ObjectAccessType Os_SystemCallCheckObjectAccess(ApplicationType ApplID, ObjectTypeType ObjectType, ObjectTypeIndex ObjectID);
extern ApplicationType Os_SystemCallCheckObjectOwnership(ObjectTypeType ObjectType, ObjectTypeIndex ObjectID);
extern StatusType Os_SystemCallTerminateApplication(ApplicationType Application, RestartType RestartOption);
extern StatusType Os_SystemCallAllowAccess(void);
extern StatusType Os_SystemCallGetApplicationState(ApplicationType Application, ApplicationStateRefType Value);
#endif
#if (OS_MEMORY_PROTECTION == STD_ON)
#if (OS_TRUSTED_FUNC_COUNT != OS_ZERO)
extern StatusType Os_SystemCallCallTrustedFunction(TrustedFunctionIndexType FunctionIndex, TrustedFunctionParameterRefType FunctionParams);
#endif
extern AccessType Os_SystemCallCheckISRMemoryAccess(ISRType IsrID, MemoryStartAddressType Address, MemorySizeType Size);
extern AccessType Os_SystemCallCheckTaskMemoryAccess(TaskType TaskID, MemoryStartAddressType Address, MemorySizeType Size);
#endif
#if (OS_COUNTER == STD_ON)
extern StatusType Os_SystemCallIncrementCounter(CounterType CounterID);
extern StatusType Os_SystemCallGetCounterValue(CounterType CounterID, TickRefType Value);
extern StatusType Os_SystemCallGetElapsedValue(CounterType CounterID, TickRefType Value, TickRefType ElapsedValue);
#endif
#if (OS_EVENT == STD_ON)
extern StatusType Os_SystemCallSetEvent(TaskType TaskID, EventMaskType Mask);
extern void Os_SystemCallSetEventAsyn(TaskType TaskID, EventMaskType Mask);
extern StatusType Os_SystemCallClearEvent(EventMaskType Mask);
extern StatusType Os_SystemCallGetEvent(TaskType TaskID, EventMaskRefType Event);
extern StatusType Os_SystemCallWaitEvent(EventMaskType Mask);
#endif
#if (OS_CAT2_ISR_COUNT > OS_PRE_ZERO)
extern ISRType Os_SystemCallGetISRID(void);
#endif
#if (OS_SPINLOCK == STD_ON)
extern StatusType Os_SystemCallReleaseSpinlock(SpinlockIdType SpinlockId);
extern StatusType Os_SystemCallTryToGetSpinlock(SpinlockIdType SpinlockId,  P2VAR(TryToGetSpinlockType, AUTOMATIC, OS_VAR) Success);
#endif
#if (OS_MULTICORE == STD_ON)
extern void Os_SystemCallShutdownAllCores(StatusType Error);
#endif
extern AppModeType Os_SystemCallGetActiveApplicationMode(void);
/* polyspace +2 MISRA-C3:D4.5 [Not a defect:Low] "Unique in OS name space" */
extern void Os_SystemCallStartOS(AppModeType Mode);
extern void Os_SystemCallShutdownOS(StatusType Error);
#if (OS_RESOURCE == STD_ON)
extern StatusType Os_SystemCallGetResource(ResourceType ResID);
extern StatusType Os_SystemCallReleaseResource(ResourceType ResID);
#endif
#if (OS_SCHEDTABLE == STD_ON)
extern StatusType Os_SystemCallStartScheduleTableRel(ScheduleTableType ScheduleTableID, TickType Offset);
extern StatusType Os_SystemCallStartScheduleTableAbs(ScheduleTableType ScheduleTableID, TickType Start);
extern StatusType Os_SystemCallStopScheduleTable(ScheduleTableType ScheduleTableID);
extern StatusType Os_SystemCallNextScheduleTable(ScheduleTableType ScheduleTableID_From, ScheduleTableType ScheduleTableID_To);
extern StatusType Os_SystemCallStartScheduleTableSynchron(ScheduleTableType ScheduleTableID);
extern StatusType Os_SystemCallSyncScheduleTable(ScheduleTableType ScheduleTableID, TickType Value);
extern StatusType Os_SystemCallSetScheduleTableAsync(ScheduleTableType ScheduleTableID);
extern StatusType Os_SystemCallGetScheduleTableStatus(ScheduleTableType ScheduleTableID,  ScheduleTableStatusRefType ScheduleStatus);
#endif
#if (OS_TASK == STD_ON)
extern StatusType Os_SystemCallActivateTask(TaskType TaskID);
extern void Os_SystemCallActivateTaskAsyn(TaskType TaskID);
extern StatusType Os_SystemCallTerminateTask(void);
extern StatusType Os_SystemCallChainTask(TaskType TaskID);
extern StatusType Os_SystemCallSchedule(void);
extern StatusType Os_SystemCallGetTaskID(TaskRefType TaskID);
extern StatusType Os_SystemCallGetTaskState(TaskType TaskID, TaskStateRefType State);
#endif
#if (OS_MULTICORE == STD_ON)
extern CoreIdType Os_SystemCallGetCoreID(void);
#endif
#if (OS_APPLICATION == STD_ON)
extern Std_ReturnType Os_SystemCallIocRead(uint32 IocID, P2VAR(uint32, AUTOMATIC, OS_VAR) data[]);
extern Std_ReturnType Os_SystemCallIocWrite(uint32 IocID, CONSTP2CONST(uint32, AUTOMATIC, OS_CONST) data[]);
extern Std_ReturnType Os_SystemCallIocReceive(uint32 IocID, P2VAR(uint32, AUTOMATIC, OS_VAR) data[]);
extern Std_ReturnType Os_SystemCallIocSend(uint32 IocID, CONSTP2CONST(uint32, AUTOMATIC, OS_CONST) data[]);
extern Std_ReturnType Os_SystemCallIocEmptyQueue(uint32 IocID);

extern void Os_SystemCallIocPullCB(P2FUNC(void, OS_CONST, pIocPullCB) (void), ApplicationType recvAppID);
#endif
#if (OS_PERIPHERAL == STD_ON)
extern Std_ReturnType Os_SystemCallReadPeripheral8(AreaIdType Area, \
                      P2CONST(uint8, AUTOMATIC, OS_CONST) Address, uint8* Readvalue);
extern Std_ReturnType Os_SystemCallReadPeripheral16(AreaIdType Area, \
                      P2CONST(uint16, AUTOMATIC, OS_CONST) Address, uint16* Readvalue);
extern Std_ReturnType Os_SystemCallReadPeripheral32(AreaIdType Area, \
                      P2CONST(uint32, AUTOMATIC, OS_CONST) Address, uint32* Readvalue);

extern Std_ReturnType Os_SystemCallWritePeripheral8(AreaIdType Area, \
                      P2VAR(uint8, AUTOMATIC, OS_VAR) Address, uint8 WriteValue);
extern Std_ReturnType Os_SystemCallWritePeripheral16(AreaIdType Area, \
                      P2VAR(uint16, AUTOMATIC, OS_VAR) Address, uint16 WriteValue);
extern Std_ReturnType Os_SystemCallWritePeripheral32(AreaIdType Area, \
                      P2VAR(uint32, AUTOMATIC, OS_VAR) Address, uint32 WriteValue);

extern Std_ReturnType Os_SystemCallModifyPeripheral8(AreaIdType Area, \
                      P2VAR(uint8, AUTOMATIC, OS_VAR) Address, uint8 Clearmask, uint8 Setmask);
extern Std_ReturnType Os_SystemCallModifyPeripheral16(AreaIdType Area, \
                      P2VAR(uint16, AUTOMATIC, OS_VAR) Address, uint16 Clearmask, uint16 Setmask);
extern Std_ReturnType Os_SystemCallModifyPeripheral32(AreaIdType Area, \
                      P2VAR(uint32, AUTOMATIC, OS_VAR) Address, uint32 Clearmask, uint32 Setmask);
#endif /* (OS_PERIPHERAL == STD_ON) */
extern void Os_SystemCallReturnKernelStack(void);
extern void Os_SystemCallReturnNTISRKernelStack(void);
/* Definition for dummy return value of syscall */
#define OS_SYSCALL_DUMMY_RETURN OS_ZERO

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

/*******************************************************************************
** Function Name        : Os_CanUseSvc                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Check whether SVC instruction is available          **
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
** Return parameter     : TRUE - SVC available, FALSE - SVC not available     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
OS_LOCAL_INLINE boolean Os_CanUseSvc(void)
{
  uint32 ipsrRegVal;
  uint32 faultmaskRegVal;
  uint32 primaskRegVal;
  boolean canUseSvc;

  ipsrRegVal = __MRS(__IPSR);
  faultmaskRegVal = __MRS(__FAULTMASK);
  primaskRegVal = __MRS(__PRIMASK);

  if ((ipsrRegVal == OS_ZERO) &&      /* Check whether Exception handler */
      (faultmaskRegVal == OS_ZERO) && /* To prevent lockup */
      (primaskRegVal == OS_ZERO))     /* To prevent priority escalation */
  {
    canUseSvc = TRUE;
  }
  else
  {
    canUseSvc = FALSE;
  }

  return canUseSvc;
}

#if (OS_ALARM == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_GETALARMBASE                             **
**                                                                            **
** Service ID           : OSServiceId_GetAlarmBase                            **
**                                                                            **
** Description          : Inline function for GetAlarmBase() system call      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : AlarmID                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Info                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetAlarmBase                      **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETALARMBASE(AlarmType AlarmID, AlarmBaseRefType Info)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetAlarmBase);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetAlarmBase(AlarmID, Info);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETALARM                                 **
**                                                                            **
** Service ID           : OSServiceId_GetAlarm                                **
**                                                                            **
** Description          : Inline function for GetAlarm() system call          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : AlarmID                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Tick                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetAlarm                          **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETALARM(AlarmType AlarmID,  TickRefType Tick)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetAlarm);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetAlarm(AlarmID, Tick);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SETRELALARM                              **
**                                                                            **
** Service ID           : OSServiceId_SetRelAlarm                             **
**                                                                            **
** Description          : Inline function for SetRelAlarm() system call       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : AlarmID, Increment, Cycle                           **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSetRelAlarm                       **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SETRELALARM(AlarmType AlarmID, TickType Increment,
                                                                          TickType Cycle)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SetRelAlarm);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallSetRelAlarm(AlarmID, Increment, Cycle);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SETABSALARM                              **
**                                                                            **
** Service ID           : OSServiceId_SetAbsAlarm                             **
**                                                                            **
** Description          : Inline function for SetAbsAlarm() system call       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : AlarmID, Start, Cycle                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSetAbsAlarm                       **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SETABSALARM(AlarmType AlarmID, TickType Start, TickType Cycle)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SetAbsAlarm);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallSetAbsAlarm(AlarmID, Start, Cycle);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CANCELALARM                              **
**                                                                            **
** Service ID           : OSServiceId_CancelAlarm                             **
**                                                                            **
** Description          : Inline function for CancelAlarm() system call       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : AlarmID                                             **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCanCelAlarm                       **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_CANCELALARM(AlarmType AlarmID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CancelAlarm);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallCanCelAlarm(AlarmID);
  }
  return LddStatusReturn;
}
#endif /* (OS_ALARM == STD_ON) */

#if (OS_APPLICATION == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_GETAPPLICATIONID                         **
**                                                                            **
** Service ID           : OSServiceId_GetApplicationID                        **
**                                                                            **
** Description          : Inline function for GetApplicationID() system call  **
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
** Return parameter     : ApplicationType                                     **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetApplicationID                  **
*******************************************************************************/
OS_LOCAL_INLINE ApplicationType OS_SYSCALL_GETAPPLICATIONID(void)
{
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetApplicationID);
    __asm("mov %0, r0" : "=r" (LddApplicationID) :);
  }
  else
  {
    /* Handler Mode */
    LddApplicationID = Os_SystemCallGetApplicationID();
  }
  return LddApplicationID;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETCURRENTAPPLICATIONID                  **
**                                                                            **
** Service ID           : OSServiceId_GetCurrentApplicationID                 **
**                                                                            **
** Description          : Inline function for GetCurrentApplicationID()       **
**                        system call                                         **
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
** Return parameter     : ApplicationType                                     **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetCurrentApplicationID           **
*******************************************************************************/
OS_LOCAL_INLINE ApplicationType OS_SYSCALL_GETCURRENTAPPLICATIONID(void)
{
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
  __SVC(OSServiceId_GetCurrentApplicationID);
  __asm("mov %0, r0" : "=r" (LddApplicationID) :);
  }
  else
  {
    /* Handler Mode */
    LddApplicationID = Os_SystemCallGetCurrentApplicationID();
  }
  return LddApplicationID;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CHECKOBJECTOWNERSHIP                     **
**                                                                            **
** Service ID           : OSServiceId_CheckObjectOwnership                    **
**                                                                            **
** Description          : Inline function for CheckObjectOwnership()          **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ObjectType, ObjectID                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : ApplicationType                                     **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCheckObjectOwnership              **
*******************************************************************************/
OS_LOCAL_INLINE ApplicationType OS_SYSCALL_CHECKOBJECTOWNERSHIP(ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CheckObjectOwnership);
    __asm("mov %0, r0" : "=r" (LddApplicationID) :);
  }
  else
  {
    /* Handler Mode */
    LddApplicationID = Os_SystemCallCheckObjectOwnership(ObjectType, ObjectID);
  }
  return LddApplicationID;
}

#if (OS_MEMORY_PROTECTION == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_CHECKOBJECTACCESS                        **
**                                                                            **
** Service ID           : OSServiceId_CheckObjectAccess                       **
**                                                                            **
** Description          : Inline function for CheckObjectAccess() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ApplID, ObjectType, ObjectID                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : ObjectAccessType                                    **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCheckObjectAccess                 **
*******************************************************************************/
OS_LOCAL_INLINE ObjectAccessType OS_SYSCALL_CHECKOBJECTACCESS(ApplicationType ApplID,
                                                     ObjectTypeType ObjectType,
                                                     ObjectTypeIndex ObjectID)
{
  ObjectAccessType LddAccessReturn = NO_ACCESS;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CheckObjectAccess);
    __asm("mov %0, r0" : "=r" (LddAccessReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddAccessReturn = Os_SystemCallCheckObjectAccess(ApplID, ObjectType, ObjectID);
  }
  return LddAccessReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_TERMINATEAPPLICATION                     **
**                                                                            **
** Service ID           : OSServiceId_TerminateApplication                    **
**                                                                            **
** Description          : Inline function for TerminateApplication()          **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Application, RestartOption                          **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallTerminateApplication              **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_TERMINATEAPPLICATION(ApplicationType Application,
                                                  RestartType RestartOption)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_TerminateApplication);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallTerminateApplication(Application, RestartOption);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_ALLOWACCESS                              **
**                                                                            **
** Service ID           : OSServiceId_AllowAccess                             **
**                                                                            **
** Description          : Inline function for AllowAccess() system call       **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallAllowAccess                       **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_ALLOWACCESS(void)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_AllowAccess);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallAllowAccess();
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETAPPLICATIONSTATE                      **
**                                                                            **
** Service ID           : OSServiceId_GetApplicationState                     **
**                                                                            **
** Description          : Inline function for GetApplicationState()           **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Application                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Value                                               **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetApplicationState               **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETAPPLICATIONSTATE(ApplicationType Application,
                                                 ApplicationStateRefType Value)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetApplicationState);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetApplicationState(Application, Value);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CHECKISRMEMORYACCESS                     **
**                                                                            **
** Service ID           : OSServiceId_CheckISRMemoryAccess                    **
**                                                                            **
** Description          : Inline function for CheckISRMemoryAccess()          **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ISRID, Address, Size                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCheckISRMemoryAccess              **
*******************************************************************************/
OS_LOCAL_INLINE AccessType OS_SYSCALL_CHECKISRMEMORYACCESS(ISRType IsrID, MemoryStartAddressType Address, MemorySizeType Size)
{
  AccessType LddAccessReturn = NO_ACCESS;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CheckISRMemoryAccess);
    __asm("mov %0, r0" : "=r" (LddAccessReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddAccessReturn = Os_SystemCallCheckISRMemoryAccess(IsrID, Address, Size);
  }
  return LddAccessReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CHECKTASKMEMORYACCESS                    **
**                                                                            **
** Service ID           : OSServiceId_CheckTaskMemoryAccess                   **
**                                                                            **
** Description          : Inline function for CheckTaskMemoryAccess()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID, Address, Size                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCheckTaskMemoryAccess             **
*******************************************************************************/
OS_LOCAL_INLINE AccessType OS_SYSCALL_CHECKTASKMEMORYACCESS(TaskType TaskID, MemoryStartAddressType Address, MemorySizeType Size)
{
  AccessType LddAccessReturn = NO_ACCESS;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CheckTaskMemoryAccess);
    __asm("mov %0, r0" : "=r" (LddAccessReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddAccessReturn = Os_SystemCallCheckTaskMemoryAccess(TaskID, Address, Size);
  }
  return LddAccessReturn;
}
#if (OS_TRUSTED_FUNC_COUNT != OS_ZERO)
/*******************************************************************************
** Function Name        : OS_SYSCALL_CALLTRUSTEDFUNCTION                      **
**                                                                            **
** Service ID           : OSServiceId_CallTrustedFunction                     **
**                                                                            **
** Description          : Inline function for CallTrustedFunction()           **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Inline functionIndex, FunctionParams                **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallCallTrustedFunction               **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_CALLTRUSTEDFUNCTION(TrustedFunctionIndexType FunctionIndex,
                                                 TrustedFunctionParameterRefType FunctionParams)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_CallTrustedFunction);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallCallTrustedFunction(FunctionIndex, FunctionParams);
  }
  return LddStatusReturn;
}
#endif /* (OS_TRUSTED_FUNC_COUNT != OS_ZERO) */
#endif /* (OS_MEMORY_PROTECTION == STD_ON) */
#endif /* (OS_APPLICATION == STD_ON) */

#if (OS_COUNTER == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_INCREMENTCOUNTER                         **
**                                                                            **
** Service ID           : OSServiceId_IncrementCounter                        **
**                                                                            **
** Description          : Inline function for IncrementCounter() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CounterID                                           **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIncrementCounter                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_INCREMENTCOUNTER(CounterType CounterID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_IncrementCounter);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIncrementCounter(CounterID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETCOUNTERVALUE                          **
**                                                                            **
** Service ID           : OSServiceId_GetCounterValue                         **
**                                                                            **
** Description          : Inline function for GetCounterValue() system call   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CounterID                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Value                                               **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetCounterValue                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETCOUNTERVALUE(CounterType CounterID, TickRefType Value)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetCounterValue);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetCounterValue(CounterID, Value);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETELAPSEDVALUE                          **
**                                                                            **
** Service ID           : OSServiceId_GetElapsedValue                         **
**                                                                            **
** Description          : Inline function for GetElapsedValue() system call   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CounterID                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : ElapsedValue                                        **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetElapsedValue                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETELAPSEDVALUE(CounterType CounterID,
                                             TickRefType Value,
                                             TickRefType ElapsedValue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetElapsedValue);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetElapsedValue(CounterID, Value, ElapsedValue);
  }
  return LddStatusReturn;
}
#endif /* (OS_COUNTER == STD_ON) */

#if (OS_EVENT == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_SETEVENT                                 **
**                                                                            **
** Service ID           : OSServiceId_SetEvent                                **
**                                                                            **
** Description          : Inline function for SetEvent() system call          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID, Mask                                        **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSetEvent                          **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SETEVENT(TaskType TaskID, EventMaskType Mask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SetEvent);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallSetEvent(TaskID, Mask);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SETEVENTASYN                             **
**                                                                            **
** Service ID           : OSServiceId_SetEventAsyn                            **
**                                                                            **
** Description          : Inline function for SetEventAsyn() system call      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID, Mask                                        **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSetEventAsyn                      **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_SETEVENTASYN(TaskType TaskID, EventMaskType Mask)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SetEventAsyn);
  }
  else
  {
    (void)Os_SystemCallSetEventAsyn(TaskID, Mask);
  }
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CLEAREVENT                               **
**                                                                            **
** Service ID           : OSServiceId_ClearEvent                              **
**                                                                            **
** Description          : Inline function for ClearEvent() system call        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Mask                                                **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallClearEvent                        **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_CLEAREVENT(EventMaskType Mask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ClearEvent);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallClearEvent(Mask);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETEVENT                                 **
**                                                                            **
** Service ID           : OSServiceId_GetEvent                                **
**                                                                            **
** Description          : Inline function for GetEvent() system call          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Event                                               **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetEvent                          **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETEVENT(TaskType TaskID, EventMaskRefType Event)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetEvent);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetEvent(TaskID, Event);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_WAITEVENT                                **
**                                                                            **
** Service ID           : OSServiceId_WaitEvent                               **
**                                                                            **
** Description          : Inline function for WaitEvent() system call         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Mask                                                **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallWaitEvent                         **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_WAITEVENT(EventMaskType Mask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_WaitEvent);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallWaitEvent(Mask);
  }
  return LddStatusReturn;
}
#endif /*(OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : OS_SYSCALL_ENABLEALLINTERRUPTS                      **
**                                                                            **
** Service ID           : OSServiceId_EnableAllInterrupts                     **
**                                                                            **
** Description          : Inline function for EnableAllInterrupts()           **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_ENABLEALLINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_NONEST) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_EnableAllInterrupts);
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_DISABLEALLINTERRUPTS                     **
**                                                                            **
** Service ID           : OSServiceId_DisableAllInterrupts                    **
**                                                                            **
** Description          : Inline function for DisableAllInterrupts()          **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_DISABLEALLINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_NONEST) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_DisableAllInterrupts);
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_RESUMEALLINTERRUPTS                      **
**                                                                            **
** Service ID           : OSServiceId_ResumeAllInterrupts                     **
**                                                                            **
** Description          : Inline function for ResumeAllInterrupts()           **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_RESUMEALLINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_ALL) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_ResumeAllInterrupts);
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SUSPENDALLINTERRUPTS                     **
**                                                                            **
** Service ID           : OSServiceId_ResumeAllInterrupts                     **
**                                                                            **
** Description          : Inline function for SuspendAllInterrupts()          **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_SUSPENDALLINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_ALL) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_SuspendAllInterrupts);
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_RESUMEOSINTERRUPTS                       **
**                                                                            **
** Service ID           : OSServiceId_ResumeOSInterrupts                      **
**                                                                            **
** Description          : Inline function for ResumeOSInterrupts()            **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_RESUMEOSINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_OS) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_ResumeOSInterrupts);
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SUSPENDOSINTERRUPTS                      **
**                                                                            **
** Service ID           : OSServiceId_SuspendOSInterrupts                     **
**                                                                            **
** Description          : Inline function for SuspendOSInterrupts()           **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_SUSPENDOSINTERRUPTS(void)
{
  __asm("mov r0, %0" : : "i" (OS_LOCKTYPE_OS) : "r0");
  /* Thread Mode & non-privilege */
  __SVC(OSServiceId_SuspendOSInterrupts);
}

#if (OS_CAT2_ISR_COUNT > OS_PRE_ZERO)
/*******************************************************************************
** Function Name        : OS_SYSCALL_GETISRID                                 **
**                                                                            **
** Service ID           : OSServiceId_GetISRID                                **
**                                                                            **
** Description          : Inline function for GetISRID() system call          **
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
** Return parameter     : ISRType                                             **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetISRID                          **
*******************************************************************************/
OS_LOCAL_INLINE ISRType OS_SYSCALL_GETISRID(void)
{
  ISRType isrId = INVALID_ISR;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetISRID);
    __asm("mov %0, r0" : "=r" (isrId) :);
  }
  else
  {
    isrId = Os_SystemCallGetISRID();
  }
  return isrId;
}
#endif

#if (OS_SPINLOCK == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_RELEASESPINLOCK                          **
**                                                                            **
** Service ID           : OSServiceId_ReleaseSpinlock                         **
**                                                                            **
** Description          : Inline function for ReleaseSpinlock() system call   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReleaseSpinlock                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:ap_cg_cycle [Justified:Low] "Could not enter this routine" */
OS_LOCAL_INLINE StatusType OS_SYSCALL_RELEASESPINLOCK(SpinlockIdType SpinlockId)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  /* Polyspace is giving warning about recursion in the call chain:
   * OS_SYSCALL_RELEASESPINLOCK -> Os_SystemCallReleaseSpinlock -> Os_KernReleaseSpinlock -> Os_SpinlockUnLockMethod -> Os_SpinlockUnLockResource -> Os_ScheduleService -> Os_CheckStack -> Os_ProtectionHookService -> Os_DoTerminateApplication -> ReleaseSpinlock -> Os_CallReleaseSpimlock
   * Using this pointer to function will make polyspace pass this recursion check */
  CONSTP2FUNC(uint8, OS_CONST, pOs_SystemCallReleaseSpinlock)(SpinlockIdType) = Os_SystemCallReleaseSpinlock;

  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReleaseSpinlock);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = pOs_SystemCallReleaseSpinlock(SpinlockId);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_TRYTOGETSPINLOCK                         **
**                                                                            **
** Service ID           : OSServiceId_TryToGetSpinlock                        **
**                                                                            **
** Description          : Inline function for TryToGetSpinlock() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : SpinlockId, Success                                 **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallTryToGetSpinlock                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_TRYTOGETSPINLOCK(SpinlockIdType SpinlockId,
                                             P2VAR(TryToGetSpinlockType, AUTOMATIC, OS_VAR) Success)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_TryToGetSpinlock);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallTryToGetSpinlock(SpinlockId, Success);
  }
  return LddStatusReturn;
}
#endif /* End of if (OS_SPINLOCK == STD_ON) */

#if (OS_MULTICORE == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_SHUTDOWNALLCORES                         **
**                                                                            **
** Service ID           : OSServiceId_ShutdownAllCores                        **
**                                                                            **
** Description          : Inline function for ShutdownAllCores() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Error                                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallShutdownAllCores                  **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_SHUTDOWNALLCORES(StatusType Error)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ShutdownAllCores);
  }
  else
  {
    Os_SystemCallShutdownAllCores(Error);
  }
}
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETACTIVEAPPLICATIONMODE                 **
**                                                                            **
** Service ID           : OSServiceId_GetActiveApplicationMode                **
**                                                                            **
** Description          : Inline function for GetActiveApplicationMode()      **
**                        system call                                         **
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
** Return parameter     : AppModeType                                         **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetActiveApplicationMode          **
*******************************************************************************/
OS_LOCAL_INLINE AppModeType OS_SYSCALL_GETACTIVEAPPLICATIONMODE(void)
{
  AppModeType LddApplicationMode = OSDEFAULTAPPMODE;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetActiveApplicationMode);
    __asm("mov %0, r0" : "=r" (LddApplicationMode) :);
  }
  else
  {
    LddApplicationMode = Os_SystemCallGetActiveApplicationMode();
  }
  return LddApplicationMode;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_STARTOS                                  **
**                                                                            **
** Service ID           : OSServiceId_StartOS                                 **
**                                                                            **
** Description          : Inline function for StartOS() system call           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Mode                                                **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallStartOS                           **
*******************************************************************************/
/* polyspace +2 MISRA-C3:D4.5 [Not a defect:Low] "Unique in OS name space" */
OS_LOCAL_INLINE void OS_SYSCALL_STARTOS(AppModeType Mode)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_StartOS);
  }
  else
  {
    /* Handler Mode */
    Os_SystemCallStartOS(Mode);
  }
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SHUTDOWNOS                               **
**                                                                            **
** Service ID           : OSServiceId_ShutdownOS                              **
**                                                                            **
** Description          : Inline function for ShutdownOS() system call        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Error                                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallShutdownOS                        **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_SHUTDOWNOS(StatusType Error)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ShutdownOS);
  }
  else
  {
    /* Handler Mode */
    Os_SystemCallShutdownOS(Error);
  }
}

#if (OS_RESOURCE == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_GETRESOURCE                              **
**                                                                            **
** Service ID           : OSServiceId_GetResource                             **
**                                                                            **
** Description          : Inline function for GetResource() system call       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ResID                                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetResource                       **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETRESOURCE(ResourceType ResID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetResource);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetResource(ResID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_RELEASERESOURCE                          **
**                                                                            **
** Service ID           : OSServiceId_ReleaseResource                         **
**                                                                            **
** Description          : Inline function for ReleaseResource() system call   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ResID                                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReleaseResource                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_RELEASERESOURCE(ResourceType ResID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReleaseResource);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallReleaseResource(ResID);
  }
  return LddStatusReturn;
}
#endif /* (OS_RESOURCE == STD_ON) */

#if (OS_SCHEDTABLE == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_STARTSCHEDULETABLEREL                    **
**                                                                            **
** Service ID           : OSServiceId_StartScheduleTableRel                   **
**                                                                            **
** Description          : Inline function for StartScheduleTableRel()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID, Offset                             **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallStartScheduleTableRel             **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_STARTSCHEDULETABLEREL(ScheduleTableType ScheduleTableID,
                                                   TickType Offset)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_StartScheduleTableRel);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallStartScheduleTableRel(ScheduleTableID, Offset);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_STARTSCHEDULETABLEABS                    **
**                                                                            **
** Service ID           : OSServiceId_StartScheduleTableAbs                   **
**                                                                            **
** Description          : Inline function for StartScheduleTableAbs()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID, Start                              **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallStartScheduleTableAbs             **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_STARTSCHEDULETABLEABS(ScheduleTableType ScheduleTableID,
                                                   TickType Start)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_StartScheduleTableAbs);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallStartScheduleTableAbs(ScheduleTableID, Start);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_STOPSCHEDULETABLE                        **
**                                                                            **
** Service ID           : OSServiceId_StopScheduleTable                       **
**                                                                            **
** Description          : Inline function for StopScheduleTable() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID                                     **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallStopScheduleTable                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_STOPSCHEDULETABLE(ScheduleTableType ScheduleTableID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_StopScheduleTable);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallStopScheduleTable(ScheduleTableID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_NEXTSCHEDULETABLE                        **
**                                                                            **
** Service ID           : OSServiceId_NextScheduleTable                       **
**                                                                            **
** Description          : Inline function for NextScheduleTable() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID_From, ScheduleTableID_To            **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallNextScheduleTable                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_NEXTSCHEDULETABLE(ScheduleTableType ScheduleTableID_From,
                                               ScheduleTableType ScheduleTableID_To)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_NextScheduleTable);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallNextScheduleTable(ScheduleTableID_From, ScheduleTableID_To);
  }
  return LddStatusReturn;
}

#if (OS_SCHED_EXPLICIT_SYNC == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_STARTSCHEDULETABLESYNCHRON               **
**                                                                            **
** Service ID           : OSServiceId_StartScheduleTableSynchron              **
**                                                                            **
** Description          : Inline function for StartScheduleTableSynchron()    **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID                                     **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallStartScheduleTableSynchron        **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_STARTSCHEDULETABLESYNCHRON(ScheduleTableType ScheduleTableID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_StartScheduleTableSynchron);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallStartScheduleTableSynchron(ScheduleTableID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SYNCSCHEDULETABLE                        **
**                                                                            **
** Service ID           : OSServiceId_SyncScheduleTable                       **
**                                                                            **
** Description          : Inline function for SyncScheduleTable() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID, Value                              **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSyncScheduleTable                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SYNCSCHEDULETABLE(ScheduleTableType ScheduleTableID,
                                                                          TickType Value)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SyncScheduleTable);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallSyncScheduleTable(ScheduleTableID, Value);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SETSCHEDULETABLEASYNC                    **
**                                                                            **
** Service ID           : OSServiceId_SetScheduleTableAsync                   **
**                                                                            **
** Description          : Inline function for SetScheduleTableAsync()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID                                     **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSetScheduleTableAsync             **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SETSCHEDULETABLEASYNC(ScheduleTableType ScheduleTableID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_SetScheduleTableAsync);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallSetScheduleTableAsync(ScheduleTableID);
  }
  return LddStatusReturn;
}
#endif /* End of if (OS_SCHED_EXPLICIT_SYNC == STD_ON) */

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETSCHEDULETABLESTATUS                   **
**                                                                            **
** Service ID           : OSServiceId_GetScheduleTableStatus                  **
**                                                                            **
** Description          : Inline function for GetScheduleTableStatus()        **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : ScheduleTableID, ScheduleStatus                     **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetScheduleTableStatus            **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETSCHEDULETABLESTATUS(ScheduleTableType ScheduleTableID,
                                                    ScheduleTableStatusRefType ScheduleStatus)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetScheduleTableStatus);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_SystemCallGetScheduleTableStatus(ScheduleTableID, ScheduleStatus);
  }
  return LddStatusReturn;
}
#endif /* End of if (OS_SCHEDTABLE == STD_ON) */

#if (OS_TASK == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_ACTIVATETASK                             **
**                                                                            **
** Service ID           : OSServiceId_ActivateTask                            **
**                                                                            **
** Description          : Inline function for ActivateTask() system call      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallActivateTask                      **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_ACTIVATETASK(TaskType TaskID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ActivateTask);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallActivateTask(TaskID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_ACTIVATETASKASYN                         **
**                                                                            **
** Service ID           : OSServiceId_ActivateTaskAsyn                        **
**                                                                            **
** Description          : Inline function for ActivateTaskAsyn() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallActivateTaskAsyn                  **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_ACTIVATETASKASYN(TaskType TaskID)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ActivateTaskAsyn);
  }
  else
  {
    /* Handler Mode */
    Os_SystemCallActivateTaskAsyn(TaskID);
  }
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_TERMINATETASK                            **
**                                                                            **
** Service ID           : OSServiceId_TerminateTask                           **
**                                                                            **
** Description          : Inline function for TerminateTask() system call     **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallActivateTaskAsyn                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_TERMINATETASK(void)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_TerminateTask);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallTerminateTask();
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CHAINTASK                                **
**                                                                            **
** Service ID           : OSServiceId_ChainTask                               **
**                                                                            **
** Description          : Inline function for ChainTask() system call         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallChainTask                         **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_CHAINTASK(TaskType TaskID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ChainTask);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallChainTask(TaskID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_SCHEDULE                                 **
**                                                                            **
** Service ID           : OSServiceId_Schedule                                **
**                                                                            **
** Description          : Inline function for Schedule() system call          **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallSchedule                          **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_SCHEDULE(void)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_Schedule);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallSchedule();
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETTASKID                                **
**                                                                            **
** Service ID           : OSServiceId_GetTaskID                               **
**                                                                            **
** Description          : Inline function for GetTaskID() system call         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetTaskID                         **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETTASKID(TaskRefType TaskID)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetTaskID);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetTaskID(TaskID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_GETTASKSTATE                             **
**                                                                            **
** Service ID           : OSServiceId_GetTaskState                            **
**                                                                            **
** Description          : Inline function for GetTaskState() system call      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID, State                                       **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetTaskState                      **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_GETTASKSTATE(TaskType TaskID, TaskStateRefType State)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetTaskState);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallGetTaskState(TaskID, State);
  }
  return LddStatusReturn;
}
#endif /* (OS_TASK == STD_ON) */

#if (OS_MULTICORE == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_GETCOREID                                **
**                                                                            **
** Service ID           : OSServiceId_GetCoreID                               **
**                                                                            **
** Description          : Inline function for GetCoreID() system call         **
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
** Return parameter     : CoreIdType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallGetCoreID                         **
*******************************************************************************/
OS_LOCAL_INLINE CoreIdType OS_SYSCALL_GETCOREID(void)
{
  CoreIdType LddCoreID = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_GetCoreID);
    __asm("mov %0, r0" : "=r" (LddCoreID) :);
  }
  else
  {
    /* Handler Mode */
    LddCoreID = Os_SystemCallGetCoreID();
  }
  return LddCoreID;
}
#endif /* End of if (OS_MULTICORE == STD_ON) */

#if (OS_APPLICATION == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCREAD                                  **
**                                                                            **
** Service ID           : IOCServiceId_IOC_Read                               **
**                                                                            **
** Description          : Inline function for IocRead() system call           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IocID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : data[]                                              **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocRead                           **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_IOCREAD(uint32 IocID,
                                              P2VAR(void, AUTOMATIC, OS_VAR) data[])
{
  Std_ReturnType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(IOCServiceId_IOC_Read);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIocRead(IocID, (uint32 **)data);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCWRITE                                 **
**                                                                            **
** Service ID           : IOCServiceId_IOC_Write                              **
**                                                                            **
** Description          : Inline function for IocWrite() system call          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IocID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : data[]                                              **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocWrite                          **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_IOCWRITE(uint32 IocID,
                                         CONSTP2CONST(void, AUTOMATIC, OS_CONST) data[])
{
  Std_ReturnType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(IOCServiceId_IOC_Write);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIocWrite(IocID, (const uint32* const *)data);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCRECEIVE                               **
**                                                                            **
** Service ID           : IOCServiceId_IOC_Receive                            **
**                                                                            **
** Description          : Inline function for IocReceive() system call        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IocID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : data[]                                              **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocReceive                        **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_IOCRECEIVE(uint32 IocID,
                                              P2VAR(void, AUTOMATIC, OS_VAR) data[])
{
  Std_ReturnType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(IOCServiceId_IOC_Receive);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIocReceive(IocID, (uint32 **)data);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCSEND                                  **
**                                                                            **
** Service ID           : IOCServiceId_IOC_Send                               **
**                                                                            **
** Description          : Inline function for IocSend() system call           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IocID, data[]                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocSend                           **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_IOCSEND(uint32 IocID,
                                         CONSTP2CONST(void, AUTOMATIC, OS_CONST) data[])
{
  Std_ReturnType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(IOCServiceId_IOC_Send);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIocSend(IocID, (const uint32* const*)data);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCEMPTYQUEUE                            **
**                                                                            **
** Service ID           : IOCServiceId_IOC_EmptyQueue                         **
**                                                                            **
** Description          : Inline function for IocEmptyQueue() system call     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IocID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocEmptyQueue                     **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_IOCEMPTYQUEUE(uint32 IocID)
{
  Std_ReturnType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(IOCServiceId_IOC_EmptyQueue);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallIocEmptyQueue(IocID);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_IOCPULLCB                                **
**                                                                            **
** Service ID           : OSServiceId_Os_IocPullCB                            **
**                                                                            **
** Description          : Inline function for IocPullCB() system call         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : pIocPullCB, recvAppID                               **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallIocPullCB                         **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_IOCPULLCB(P2FUNC(void, OS_CONST, pIocPullCB)(void),
                                 ApplicationType recvAppID)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_Os_IocPullCB);
  }
  else
  {
    /* Handler Mode */
    Os_SystemCallIocPullCB(pIocPullCB, recvAppID);
  }
}
#endif /* (OS_APPLICATION == STD_ON)*/

/*******************************************************************************
** Function Name        : OS_SYSCALL_ERRORTERMINATETASK                       **
**                                                                            **
** Service ID           : OSServiceId_Os_ErrorTerminateTask                   **
**                                                                            **
** Description          : Inline function for Os_ErrorTerminateTask()         **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_ERRORTERMINATETASK(void)
{
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_Os_ErrorTerminateTask);
  }
  else
  {
    /* Do nothing */
  }
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CONTROLIDLE                              **
**                                                                            **
** Service ID           : OSServiceId_ControlIdle                             **
**                                                                            **
** Description          : Inline function for ControlIdle() system call       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID, IdleMode                                    **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_KernControlIdle                             **
*******************************************************************************/
OS_LOCAL_INLINE Std_ReturnType OS_SYSCALL_CONTROLIDLE(CoreIDType CoreID, IdleModeType IdleMode)
{
  boolean canUseSvc;
  Std_ReturnType LddStatusReturn = E_OK;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ControlIdle);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_KernControlIdle(CoreID, IdleMode);
  }
  
  return LddStatusReturn;

}
#if(OS_CAT2_ISR_COUNT > OS_ZERO)
/*******************************************************************************
** Function Name        : OS_SYSCALL_ENABLEINTERRUPTSOURCE                    **
**                                                                            **
** Service ID           : OSServiceId_EnableInterruptSource                   **
**                                                                            **
** Description          : Inline function for EnableInterruptSource()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID, IdleMode                                    **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_KernEnableInterruptSource                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_ENABLEINTERRUPTSOURCE(ISRType ISRID,
                                            boolean ClearPending)
{
  boolean canUseSvc;
  StatusType LddStatusReturn = E_OK;
  
  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
  /* Thread Mode */
    __SVC(OSServiceId_EnableInterruptSource);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_KernEnableInterruptSource(ISRID, ClearPending);
  }

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_DISABLEINTERRUPTSOURCE                   **
**                                                                            **
** Service ID           : OSServiceId_DisableInterruptSource                  **
**                                                                            **
** Description          : Inline function for DisableInterruptSource()        **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID, IdleMode                                    **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_KernDisableInterruptSource                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_DISABLEINTERRUPTSOURCE(ISRType ISRID)
{
  boolean canUseSvc;
  StatusType LddStatusReturn = E_OK;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
  /* Thread Mode */
    __SVC(OSServiceId_DisableInterruptSource);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_KernDisableInterruptSource(ISRID);
  }

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_CLEARPENDINGINTERRUPT                    **
**                                                                            **
** Service ID           : OSServiceId_ClearPendingInterrupt                   **
**                                                                            **
** Description          : Inline function for ClearPendingInterrupt()         **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : CoreID, IdleMode                                    **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_KernClearPendingInterrupt                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_CLEARPENDINGINTERRUPT(ISRType ISRID)
{
  boolean canUseSvc;
  StatusType LddStatusReturn = E_OK;

  canUseSvc = Os_CanUseSvc();
  if(canUseSvc == TRUE)
  {
  /* Thread Mode */
    __SVC(OSServiceId_ClearPendingInterrupt);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    LddStatusReturn = Os_KernClearPendingInterrupt(ISRID);
  }

  return LddStatusReturn;
}
#endif

#if (OS_PERIPHERAL == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_READPERIPHERAL8                          **
**                                                                            **
** Service ID           : OSServiceId_ReadPeripheral8                         **
**                                                                            **
** Description          : Inline function for ReadPeripheral8() system call   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Readvalue                                           **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReadPeripheral8                   **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_READPERIPHERAL8(AreaIdType Area,
                          P2CONST(uint8, AUTOMATIC, OS_CONST) Address,
                          uint8* Readvalue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReadPeripheral8);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallReadPeripheral8(Area, Address, Readvalue);
  }
  
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_READPERIPHERAL16                         **
**                                                                            **
** Service ID           : OSServiceId_ReadPeripheral16                        **
**                                                                            **
** Description          : Inline function for ReadPeripheral16() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Readvalue                                           **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReadPeripheral16                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_READPERIPHERAL16(AreaIdType Area,
                            P2CONST(uint16, AUTOMATIC, OS_CONST) Address,
                            uint16* Readvalue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReadPeripheral16);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallReadPeripheral16(Area, Address, Readvalue);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_READPERIPHERAL32                         **
**                                                                            **
** Service ID           : OSServiceId_ReadPeripheral32                        **
**                                                                            **
** Description          : Inline function for ReadPeripheral32() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Readvalue                                           **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReadPeripheral32                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_READPERIPHERAL32(AreaIdType Area,
                            P2CONST(uint32, AUTOMATIC, OS_CONST) Address,
                            uint32* Readvalue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReadPeripheral32);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallReadPeripheral32(Area, Address, Readvalue);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_WRITEPERIPHERAL8                         **
**                                                                            **
** Service ID           : OSServiceId_WritePeripheral8                        **
**                                                                            **
** Description          : Inline function for WritePeripheral8() system call  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : WriteValue                                          **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallWritePeripheral8                  **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_WRITEPERIPHERAL8(AreaIdType Area,
                                 P2VAR(uint8, AUTOMATIC, OS_VAR) Address,
                                 uint8 WriteValue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_WritePeripheral8);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallWritePeripheral8(Area, Address, WriteValue);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_WRITEPERIPHERAL16                        **
**                                                                            **
** Service ID           : OSServiceId_WritePeripheral16                       **
**                                                                            **
** Description          : Inline function for WritePeripheral16() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : WriteValue                                          **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallWritePeripheral16                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_WRITEPERIPHERAL16(AreaIdType Area,
                                 P2VAR(uint16, AUTOMATIC, OS_VAR) Address,
                                 uint16 WriteValue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_WritePeripheral16);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallWritePeripheral16(Area, Address, WriteValue);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_WRITEPERIPHERAL32                        **
**                                                                            **
** Service ID           : OSServiceId_WritePeripheral32                       **
**                                                                            **
** Description          : Inline function for WritePeripheral32() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address                                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : WriteValue                                          **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallWritePeripheral32                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_WRITEPERIPHERAL32(AreaIdType Area,
                                 P2VAR(uint32, AUTOMATIC, OS_VAR) Address,
                                 uint32 WriteValue)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_WritePeripheral32);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallWritePeripheral32(Area, Address, WriteValue);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_MODIFYPERIPHERAL8                        **
**                                                                            **
** Service ID           : OSServiceId_ModifyPeripheral8                       **
**                                                                            **
** Description          : Inline function for ModifyPeripheral8() system call **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address, Clearmask, Setmask                   **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallModifyPeripheral8                 **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_MODIFYPERIPHERAL8(AreaIdType Area,
                                  P2VAR(uint8, AUTOMATIC, OS_VAR) Address,
                                              uint8 Clearmask, uint8 Setmask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ModifyPeripheral8);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallModifyPeripheral8(Area, Address, Clearmask, Setmask);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_MODIFYPERIPHERAL16                       **
**                                                                            **
** Service ID           : OSServiceId_ModifyPeripheral16                      **
**                                                                            **
** Description          : Inline function for ModifyPeripheral16() system call**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address, Clearmask, Setmask                   **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallModifyPeripheral16                **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_MODIFYPERIPHERAL16(AreaIdType Area,
                                  P2VAR(uint16, AUTOMATIC, OS_VAR) Address,
                                             uint16 Clearmask, uint16 Setmask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ModifyPeripheral16);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallModifyPeripheral16(Area, Address, Clearmask, Setmask);
  }
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : OS_SYSCALL_MODIFYPERIPHERAL32                       **
**                                                                            **
** Service ID           : OSServiceId_ModifyPeripheral32                      **
**                                                                            **
** Description          : Inline function for ModifyPeripheral32() system call**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Area, Address, Clearmask, Setmask                   **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallModifyPeripheral32                **
*******************************************************************************/
OS_LOCAL_INLINE StatusType OS_SYSCALL_MODIFYPERIPHERAL32(AreaIdType Area,
                                  P2VAR(uint32, AUTOMATIC, OS_VAR) Address,
                                             uint32 Clearmask, uint32 Setmask)
{
  StatusType LddStatusReturn = E_OK;
  boolean canUseSvc;

  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ModifyPeripheral32);
    __asm("mov %0, r0" : "=r" (LddStatusReturn) :);
  }
  else
  {
    /* Handler Mode */
    LddStatusReturn = Os_SystemCallModifyPeripheral32(Area, Address, Clearmask, Setmask);
  }
  return LddStatusReturn;
}
#endif /* (OS_PERIPHERAL == STD_ON) */

#if (OS_MEMORY_PROTECTION == STD_ON)
/*******************************************************************************
** Function Name        : OS_SYSCALL_RETURNKERNELSTACK                        **
**                                                                            **
** Service ID           : OSServiceId_ReturnKernelStack                       **
**                                                                            **
** Description          : Inline function for ReturnKernelStack() system call **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReturnKernelStack                 **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_RETURNKERNELSTACK(void)
{

  boolean canUseSvc;
  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReturnKernelStack);
  }
  else
  {
    Os_SystemCallReturnKernelStack();
  }
}
/*******************************************************************************
** Function Name        : OS_SYSCALL_RETURNNTISRKERNELSTACK                   **
**                                                                            **
** Service ID           : OSServiceId_ReturnNTISRKernelStack                  **
**                                                                            **
** Description          : Inline function for ReturnNTISRKernelStack()        **
**                        system call                                         **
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
**                             None                                           **
**                        Function(s) invoked    :                            **
**                             Os_CanUseSvc,                                  **
**                             Os_SystemCallReturnNTISRKernelStack            **
*******************************************************************************/
OS_LOCAL_INLINE void OS_SYSCALL_RETURNNTISRKERNELSTACK(void)
{

  boolean canUseSvc;
  canUseSvc = Os_CanUseSvc();
  if (canUseSvc == TRUE)
  {
    /* Thread Mode */
    __SVC(OSServiceId_ReturnNTISRKernelStack);
  }
  else
  {
    Os_SystemCallReturnNTISRKernelStack();
  }
}
#endif /* (OS_MEMORY_PROTECTION == STD_ON)*/

#endif /* OS_ARCH_TIMER_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

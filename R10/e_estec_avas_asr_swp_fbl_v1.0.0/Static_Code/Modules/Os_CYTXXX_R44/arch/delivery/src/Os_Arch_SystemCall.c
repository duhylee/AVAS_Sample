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
**  SRC-MODULE: Os_Arch_SystemCall.c                                          **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of system call specific functionality               **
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
** 2.0.0     07-Mar-2025    HJKim         Jira    CP44-12057                  **
** 1.0.0     28-Nov-2023    JHLim         JIRA #CP44-2916                     **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:11.1 [Justified:Low] "To meet the system call interface" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "To meet the system call interface" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "To meet system call interface" */
/* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_SystemCallTable.h"
#include "Os_Arch_SystemCall.h"
#include "Os_Arch_Interrupt.h"
#include "Os_Arch_Ram.h"
#include "Os_Arch_Except.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
#if (OS_ALARM == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallGetAlarmBase                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetAlarmBase() system call             **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack, Os_KernGetAlarmBase,   **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS                          **
*******************************************************************************/
FUNC(StatusType, OS_CODE) Os_SystemCallGetAlarmBase(AlarmType AlarmID, AlarmBaseRefType Info)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(AlarmID, (uint32)Info, (uint32)0, \
                                                                (uint32)0, (uint32)0, (uint32)Os_KernGetAlarmBase);
  }
  else
  {
    LddStatusReturn = Os_KernGetAlarmBase(AlarmID, Info);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetAlarm                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetAlarm() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack, Os_KernGetAlarm,       **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS                          **
*******************************************************************************/
FUNC(StatusType, OS_CODE) Os_SystemCallGetAlarm(AlarmType AlarmID,  TickRefType Tick)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(AlarmID, (uint32)Tick, (uint32)0, (uint32)0, \
                                                                                (uint32)0, (uint32)Os_KernGetAlarm);
  }
  else
  {
    LddStatusReturn = Os_KernGetAlarm(AlarmID, Tick);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSetRelAlarm                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SetRelAlarm() system call              **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack, Os_KernSetRelAlarm,    **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS                          **
*******************************************************************************/
FUNC(StatusType, OS_CODE) Os_SystemCallSetRelAlarm(AlarmType AlarmID, TickType Increment, TickType Cycle)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(AlarmID, Increment, Cycle, \
                                                                      (uint32)0, (uint32)0, (uint32)Os_KernSetRelAlarm);
  }
  else
  {
    LddStatusReturn = Os_KernSetRelAlarm(AlarmID, Increment, Cycle);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSetAbsAlarm                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SetAbsAlarm() system call              **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack, Os_KernSetAbsAlarm,    **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS                          **
*******************************************************************************/
FUNC(StatusType, OS_CODE) Os_SystemCallSetAbsAlarm(AlarmType AlarmID, TickType Start, TickType Cycle)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(AlarmID, Start, Cycle, \
                                                                     (uint32)0, (uint32)0, (uint32)Os_KernSetAbsAlarm);
  }
  else
  {
    LddStatusReturn = Os_KernSetAbsAlarm(AlarmID, Start, Cycle);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallCanCelAlarm                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CancelAlarm() system call              **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack, Os_KernCancelAlarm,    **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS                          **
*******************************************************************************/
FUNC(StatusType, OS_CODE) Os_SystemCallCanCelAlarm(AlarmType AlarmID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(AlarmID, (uint32)0, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernCancelAlarm);
  }
  else
  {
    LddStatusReturn = Os_KernCancelAlarm(AlarmID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_ALARM == STD_ON) */

#if (OS_APPLICATION == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallGetApplicationID                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetApplicationID() system call         **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS, Os_KernGetApplicationID **
*******************************************************************************/
ApplicationType Os_SystemCallGetApplicationID(void)
{
  Os_OldLevel_T LddOldIntVal;
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddApplicationID = Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                              (uint32)0, (uint32)0, (uint32)Os_KernGetApplicationID);
  }
  else
  {
    LddApplicationID = Os_KernGetApplicationID();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddApplicationID;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetCurrentApplicationID                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetCurrentApplicationID() system call  **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetCurrentApplicationID                 **
*******************************************************************************/
ApplicationType Os_SystemCallGetCurrentApplicationID(void)
{
  Os_OldLevel_T LddOldIntVal;
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddApplicationID = Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                              (uint32)0, (uint32)0, (uint32)Os_KernGetCurrentApplicationID);
  }
  else
  {
    LddApplicationID = Os_KernGetCurrentApplicationID();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddApplicationID;
}

/*******************************************************************************
** Function Name        : Os_SystemCallCheckObjectOwnership                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CheckObjectOwnership() system call     **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernCheckObjectOwnership                    **
*******************************************************************************/
ApplicationType Os_SystemCallCheckObjectOwnership(ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  Os_OldLevel_T LddOldIntVal;
  ApplicationType LddApplicationID = INVALID_OSAPPLICATION;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddApplicationID = Os_CallFuncKernelStack((uint32)ObjectType, ObjectID, (uint32)0, \
                                                       (uint32)0, (uint32)0, (uint32)Os_KernCheckObjectOwnership);
  }
  else
  {
    LddApplicationID = Os_KernCheckObjectOwnership(ObjectType, ObjectID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddApplicationID;
}

#if (OS_SCALABILITY_CLASS >= OS_SC3)
/*******************************************************************************
** Function Name        : Os_SystemCallCheckObjectAccess                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CheckObjectAccess() system call        **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernCheckObjectAccess                       **
*******************************************************************************/
ObjectAccessType Os_SystemCallCheckObjectAccess(ApplicationType ApplID, ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  Os_OldLevel_T LddOldIntVal;
  ObjectAccessType LddAccessReturn = NO_ACCESS;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddAccessReturn = (ObjectAccessType)Os_CallFuncKernelStack(ApplID, (uint32)ObjectType, ObjectID, \
                                                                  (uint32)0, (uint32)0, (uint32)Os_KernCheckObjectAccess);
  }
  else
  {
    LddAccessReturn = Os_KernCheckObjectAccess(ApplID, ObjectType, ObjectID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddAccessReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallTerminateApplication                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for TerminateApplication() system call     **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernTerminateApplication                    **
*******************************************************************************/
StatusType Os_SystemCallTerminateApplication(ApplicationType Application, RestartType RestartOption)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Application, RestartOption, (uint32)0, \
                                                            (uint32)0, (uint32)0, (uint32)Os_KernTerminateApplication);
  }
  else
  {
    LddStatusReturn = Os_KernTerminateApplication(Application, RestartOption);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallAllowAccess                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for AllowAccess() system call              **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernAllowAccess                             **
*******************************************************************************/
StatusType Os_SystemCallAllowAccess(void)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernAllowAccess);
  }
  else
  {
    LddStatusReturn = Os_KernAllowAccess();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetApplicationState                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetApplicationState() system call      **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetApplicationState                     **
*******************************************************************************/
StatusType Os_SystemCallGetApplicationState(ApplicationType Application, ApplicationStateRefType Value)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Application, (uint32)Value, (uint32)0, \
                                                          (uint32)0, (uint32)0, (uint32)Os_KernGetApplicationState);
  }
  else
  {
    LddStatusReturn = Os_KernGetApplicationState(Application, Value);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_SCALABILITY_CLASS >= OS_SC3) */
#endif /* OS_APPLICATION*/
#if (OS_MEMORY_PROTECTION == STD_ON)
#if (OS_TRUSTED_FUNC_COUNT != OS_ZERO)
/*******************************************************************************
** Function Name        : Os_SystemCallCallTrustedFunction                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CallTrustedFunction() system call      **
**                        in OS-ApplicationRunning mode                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : FunctionIndex, FunctionParams                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernCallTrustedFunction                     **
*******************************************************************************/
StatusType  Os_SystemCallCallTrustedFunction(TrustedFunctionIndexType FunctionIndex, TrustedFunctionParameterRefType FunctionParams)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    /* polyspace-begin MISRA-C3:11.6 [Justified:Medium] "To handle function parameter type" */
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(FunctionIndex, (uint32)FunctionParams, (uint32)0, \
                                                                 (uint32)0, (uint32)0, (uint32)Os_KernCallTrustedFunction);
    /* polyspace-end MISRA-C3:11.6 [Justified:Medium] "To handle function parameter type" */
  }
  else
  {
    LddStatusReturn = Os_KernCallTrustedFunction(FunctionIndex, FunctionParams);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_TRUSTED_FUNC_COUNT != OS_ZERO) */

/*******************************************************************************
** Function Name        : Os_SystemCallCheckISRMemoryAccess                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CheckISRMemoryAccess() system call     **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernCheckISRMemoryAccess                    **
*******************************************************************************/
AccessType Os_SystemCallCheckISRMemoryAccess(ISRType IsrID, MemoryStartAddressType Address, MemorySizeType Size)
{
  Os_OldLevel_T LddOldIntVal;
  AccessType LddAccessReturn = NO_ACCESS;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddAccessReturn = (AccessType)Os_CallFuncKernelStack(IsrID, (uint32)Address, Size, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernCheckISRMemoryAccess);
  }
  else
  {
    LddAccessReturn = Os_KernCheckISRMemoryAccess(IsrID, Address, Size);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddAccessReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallCheckTaskMemoryAccess                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for CheckTaskMemoryAccess() system call    **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernCheckTaskMemoryAccess                   **
*******************************************************************************/
AccessType Os_SystemCallCheckTaskMemoryAccess(TaskType TaskID, MemoryStartAddressType Address, MemorySizeType Size)
{
  Os_OldLevel_T LddOldIntVal;
  AccessType LddAccessReturn = NO_ACCESS;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddAccessReturn = (AccessType)Os_CallFuncKernelStack(TaskID, (uint32)Address, Size, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernCheckTaskMemoryAccess);
  }
  else
  {
    LddAccessReturn = Os_KernCheckTaskMemoryAccess(TaskID, Address, Size);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddAccessReturn;
}
#endif /* (OS_MEMORY_PROTECTION == STD_ON) */

#if (OS_COUNTER == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallIncrementCounter                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IncrementCounter() system call         **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIncrementCounter                        **
*******************************************************************************/
StatusType Os_SystemCallIncrementCounter(CounterType CounterID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(CounterID, (uint32)0, (uint32)0, \
                                                          (uint32)0, (uint32)0, (uint32)Os_KernIncrementCounter);
  }
  else
  {
    LddStatusReturn = Os_KernIncrementCounter(CounterID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetCounterValue                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetCounterValue() system call          **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetCounterValue                         **
*******************************************************************************/
StatusType Os_SystemCallGetCounterValue(CounterType CounterID, TickRefType Value)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(CounterID, (uint32)Value, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernGetCounterValue);
  }
  else
  {
    LddStatusReturn = Os_KernGetCounterValue(CounterID, Value);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetElapsedValue                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetElapsedValue() system call          **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetElapsedValue                         **
*******************************************************************************/
StatusType Os_SystemCallGetElapsedValue(CounterType CounterID, TickRefType Value, TickRefType ElapsedValue)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(CounterID, (uint32)Value, (uint32)ElapsedValue, \
                                                                   (uint32)0, (uint32)0, (uint32)Os_KernGetElapsedValue);
  }
  else
  {
    LddStatusReturn = Os_KernGetElapsedValue(CounterID, Value, ElapsedValue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_COUNTER == STD_ON) */

#if (OS_EVENT == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallSetEvent                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SetEvent() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernSetEvent                                **
*******************************************************************************/
StatusType Os_SystemCallSetEvent(TaskType TaskID, EventMaskType Mask)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(TaskID, (uint32)Mask, (uint32)0, \
                                                                  (uint32)0, (uint32)0, (uint32)Os_KernSetEvent);
  }
  else
  {
    LddStatusReturn = Os_KernSetEvent(TaskID, Mask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSetEventAsyn                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SetEventAsyn() system call             **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernSetEventAsyn                            **
*******************************************************************************/
void Os_SystemCallSetEventAsyn(TaskType TaskID, EventMaskType Mask)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack(TaskID, (uint32)Mask, (uint32)0, \
                                                                  (uint32)0, (uint32)0, (uint32)Os_KernSetEventAsyn);
  }
  else
  {
    Os_KernSetEventAsyn(TaskID, Mask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}


/*******************************************************************************
** Function Name        : Os_SystemCallClearEvent                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ClearEvent() system call               **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernClearEvent                              **
*******************************************************************************/
StatusType Os_SystemCallClearEvent(EventMaskType Mask)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)Mask, (uint32)0, (uint32)0, \
                                                            (uint32)0, (uint32)0, (uint32)Os_KernClearEvent);
  }
  else
  {
    LddStatusReturn = Os_KernClearEvent(Mask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetEvent                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetEvent() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetEvent                                **
*******************************************************************************/
StatusType Os_SystemCallGetEvent(TaskType TaskID, EventMaskRefType Event)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(TaskID, (uint32)Event, (uint32)0, \
                                                               (uint32)0, (uint32)0, (uint32)Os_KernGetEvent);
  }
  else
  {
    LddStatusReturn = Os_KernGetEvent(TaskID, Event);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallWaitEvent                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for WaitEvent() system call                **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernWaitEvent                               **
*******************************************************************************/
StatusType Os_SystemCallWaitEvent(EventMaskType Mask)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)Mask, (uint32)0, (uint32)0, \
                                                            (uint32)0, (uint32)0, (uint32)Os_KernWaitEvent);
  }
  else
  {
    LddStatusReturn = Os_KernWaitEvent(Mask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /*(OS_EVENT == STD_ON) */

#if (OS_CAT2_ISR_COUNT > OS_PRE_ZERO)
/*******************************************************************************
** Function Name        : Os_SystemCallGetISRID                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetISRID() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetISRID                                **
*******************************************************************************/
ISRType Os_SystemCallGetISRID(void)
{
  Os_OldLevel_T LddOldIntVal;
  ISRType LddIsrId = INVALID_ISR;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddIsrId = Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                      (uint32)0, (uint32)0, (uint32)Os_KernGetISRID);
  }
  else
  {
    LddIsrId = Os_KernGetISRID();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddIsrId;
}
#endif

#if (OS_SPINLOCK == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallReleaseSpinlock                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReleaseSpinlock() system call          **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernReleaseSpinlock                         **
*******************************************************************************/
/* polyspace +2 MISRA-C3:17.2 [Justified:Low] "Os_KernReleaseSpinlock -> Os_SpinlockUnLockMethod -> Os_ScheduleService  -> Os_CheckStack -> Os_ProtectionHookService -> Os_KillTaskOrISR -> ReleaseSpinlock -> OS_SYSCALL_RELEASESPINLOCK -> Os_SystemCallReleaseSpinlock" */
/* polyspace +1 CODE-METRIC:ap _ cg _ cycle [Justified:Low] "Could not enter this routine" */
StatusType  Os_SystemCallReleaseSpinlock(SpinlockIdType SpinlockId)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(SpinlockId, (uint32)0, (uint32)0, \
                                                              (uint32)0, (uint32)0, (uint32)Os_KernReleaseSpinlock);
  }
  else
  {
    LddStatusReturn = Os_KernReleaseSpinlock(SpinlockId);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallTryToGetSpinlock                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for TryToGetSpinlock() system call         **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernTryToGetSpinlock                        **
*******************************************************************************/
StatusType Os_SystemCallTryToGetSpinlock(SpinlockIdType SpinlockId,  P2VAR(TryToGetSpinlockType, AUTOMATIC, OS_VAR) Success)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(SpinlockId, (uint32)Success, (uint32)0, \
                                                                  (uint32)0, (uint32)0, (uint32)Os_KernTryToGetSpinlock);
  }
  else
  {
    LddStatusReturn = Os_KernTryToGetSpinlock(SpinlockId, Success);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* End of if (OS_SPINLOCK == STD_ON) */

#if (OS_MULTICORE == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallShutdownAllCores                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ShutdownAllCores() system call         **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernShutdownAllCores                        **
*******************************************************************************/
void Os_SystemCallShutdownAllCores(StatusType Error)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack((uint32)Error, (uint32)0, (uint32)0, \
                                          (uint32)0, (uint32)0, (uint32)Os_KernShutdownAllCores);
  }
  else
  {
    Os_KernShutdownAllCores(Error);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_SystemCallGetActiveApplicationMode               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetActiveApplicationMode() system call **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetActiveApplicationMode                **
*******************************************************************************/
AppModeType Os_SystemCallGetActiveApplicationMode(void)
{
  Os_OldLevel_T LddOldIntVal;
  AppModeType LddApplicationMode = OSDEFAULTAPPMODE;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddApplicationMode = Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                                (uint32)0, (uint32)0, (uint32)Os_KernGetActiveApplicationMode);
  }
  else
  {
    LddApplicationMode = Os_KernGetActiveApplicationMode();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddApplicationMode;
}

/*******************************************************************************
** Function Name        : Os_SystemCallStartOS                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for StartOS() system call                  **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernStartOS                                 **
*******************************************************************************/
/* polyspace +2 MISRA-C3:D4.5 [Not a defect:Low] "Unique in OS name space" */
void Os_SystemCallStartOS(AppModeType Mode)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  /* polyspace-begin RTE:UNR [Justified:Low] "check status" */
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack(Mode, (uint32)0, (uint32)0, \
                                               (uint32)0, (uint32)0, (uint32)Os_KernStartOS);
  }
  else
  {
    Os_KernStartOS(Mode);
  }
  /* polyspace-end RTE:UNR */
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}

/*******************************************************************************
** Function Name        : Os_SystemCallShutdownOS                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ShutdownOS() system call               **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernShutdownOS                              **
*******************************************************************************/
void Os_SystemCallShutdownOS(StatusType Error)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack((uint32)Error, (uint32)0, (uint32)0, \
                                                (uint32)0, (uint32)0, (uint32)Os_KernShutdownOS);
  }
  else
  {
    Os_KernShutdownOS(Error);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}

#if (OS_RESOURCE == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallGetResource                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetResource() system call              **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetResource                             **
*******************************************************************************/
StatusType Os_SystemCallGetResource(ResourceType ResID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ResID, (uint32)0, (uint32)0, \
                                                           (uint32)0, (uint32)0, (uint32)Os_KernGetResource);
  }
  else
  {
    LddStatusReturn = Os_KernGetResource(ResID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallReleaseResource                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReleaseResource() system call          **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernReleaseResource                         **
*******************************************************************************/
StatusType Os_SystemCallReleaseResource(ResourceType ResID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ResID, (uint32)0, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernReleaseResource);
  }
  else
  {
    LddStatusReturn = Os_KernReleaseResource(ResID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_RESOURCE == STD_ON) */

#if (OS_SCHEDTABLE == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallStartScheduleTableRel                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for StartScheduleTableRel() system call    **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernStartScheduleTableRel                   **
*******************************************************************************/
StatusType Os_SystemCallStartScheduleTableRel(ScheduleTableType ScheduleTableID, TickType Offset)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, Offset, (uint32)0, \
                                                               (uint32)0, (uint32)0, (uint32)Os_KernStartScheduleTableRel);
  }
  else
  {
    LddStatusReturn = Os_KernStartScheduleTableRel(ScheduleTableID, Offset);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallStartScheduleTableAbs                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for StartScheduleTableAbs() system call    **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernStartScheduleTableAbs                   **
*******************************************************************************/
StatusType Os_SystemCallStartScheduleTableAbs(ScheduleTableType ScheduleTableID, TickType Start)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, Start, (uint32)0, \
                                                                (uint32)0, (uint32)0, (uint32)Os_KernStartScheduleTableAbs);
  }
  else
  {
    LddStatusReturn = Os_KernStartScheduleTableAbs(ScheduleTableID, Start);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallStopScheduleTable                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for StopScheduleTable() system call        **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernStopScheduleTable                       **
*******************************************************************************/
StatusType Os_SystemCallStopScheduleTable(ScheduleTableType ScheduleTableID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, (uint32)0, (uint32)0, \
                                                               (uint32)0, (uint32)0, (uint32)Os_KernStopScheduleTable);
  }
  else
  {
    LddStatusReturn = Os_KernStopScheduleTable(ScheduleTableID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallNextScheduleTable                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for NextScheduleTable() system call        **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernNextScheduleTable                       **
*******************************************************************************/
StatusType Os_SystemCallNextScheduleTable(ScheduleTableType ScheduleTableID_From, ScheduleTableType ScheduleTableID_To)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID_From, ScheduleTableID_To, (uint32)0, \
                                                                             (uint32)0, (uint32)0, (uint32)Os_KernNextScheduleTable);
  }
  else
  {
    LddStatusReturn = Os_KernNextScheduleTable(ScheduleTableID_From, ScheduleTableID_To);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

#if (OS_SCHED_EXPLICIT_SYNC == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallStartScheduleTableSynchron             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for StartScheduleTableSynchron() system    **
**                        call in OS-ApplicationRunning mode                  **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernStartScheduleTableSynchron              **
*******************************************************************************/
StatusType Os_SystemCallStartScheduleTableSynchron(ScheduleTableType ScheduleTableID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, (uint32)0, (uint32)0, \
                                                              (uint32)0, (uint32)0, (uint32)Os_KernStartScheduleTableSynchron);
  }
  else
  {
    LddStatusReturn = Os_KernStartScheduleTableSynchron(ScheduleTableID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSyncScheduleTable                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SyncScheduleTable() system call        **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernSyncScheduleTable                       **
*******************************************************************************/
StatusType Os_SystemCallSyncScheduleTable(ScheduleTableType ScheduleTableID, TickType Value)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, Value, (uint32)0, \
                                                                (uint32)0, (uint32)0, (uint32)Os_KernSyncScheduleTable);
  }
  else
  {
    LddStatusReturn = Os_KernSyncScheduleTable(ScheduleTableID, Value);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSetScheduleTableAsync                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for SetScheduleTableAsync() system call    **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernSetScheduleTableAsync                   **
*******************************************************************************/
StatusType Os_SystemCallSetScheduleTableAsync(ScheduleTableType ScheduleTableID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, (uint32)0, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernSetScheduleTableAsync);
  }
  else
  {
    LddStatusReturn = Os_KernSetScheduleTableAsync(ScheduleTableID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* End of if (OS_SCHED_EXPLICIT_SYNC == STD_ON) */

/*******************************************************************************
** Function Name        : Os_SystemCallGetScheduleTableStatus                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetScheduleTableStatus() system call   **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetScheduleTableStatus                  **
*******************************************************************************/
StatusType Os_SystemCallGetScheduleTableStatus(ScheduleTableType ScheduleTableID,  ScheduleTableStatusRefType ScheduleStatus)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(ScheduleTableID, (uint32)ScheduleStatus, (uint32)0, \
                                                                 (uint32)0, (uint32)0, (uint32)Os_KernGetScheduleTableStatus);
  }
  else
  {
    LddStatusReturn = Os_KernGetScheduleTableStatus(ScheduleTableID, ScheduleStatus);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* End of if (OS_SCHEDTABLE == STD_ON) */

#if (OS_TASK == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallActivateTask                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ActivateTask() system call             **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernActivateTask                            **
*******************************************************************************/
StatusType Os_SystemCallActivateTask(TaskType TaskID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(TaskID, (uint32)0, (uint32)0, \
                                                            (uint32)0, (uint32)0, (uint32)Os_KernActivateTask);
  }
  else
  {
    LddStatusReturn = Os_KernActivateTask(TaskID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallActivateTaskAsyn                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ActivateTaskAsyn() system call         **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernActivateTaskAsyn                        **
*******************************************************************************/
void Os_SystemCallActivateTaskAsyn(TaskType TaskID)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack(TaskID, (uint32)0, (uint32)0, \
                                                            (uint32)0, (uint32)0, (uint32)Os_KernActivateTaskAsyn);
  }
  else
  {
    Os_KernActivateTaskAsyn(TaskID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

}

/*******************************************************************************
** Function Name        : Os_SystemCallTerminateTask                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for TerminateTask() system call            **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernTerminateTask                           **
*******************************************************************************/
StatusType Os_SystemCallTerminateTask(void)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                                         (uint32)0, (uint32)0, (uint32)Os_KernTerminateTask);
  }
  else
  {
    LddStatusReturn = Os_KernTerminateTask();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallChainTask                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ChainTask() system call                **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernChainTask                               **
*******************************************************************************/
StatusType Os_SystemCallChainTask(TaskType TaskID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(TaskID, (uint32)0, (uint32)0, \
                                                        (uint32)0, (uint32)0, (uint32)Os_KernChainTask);
  }
  else
  {
    LddStatusReturn = Os_KernChainTask(TaskID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallSchedule                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for Schedule() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernSchedule                                **
*******************************************************************************/
StatusType Os_SystemCallSchedule(void)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                                          (uint32)0, (uint32)0, (uint32)Os_KernSchedule);
  }
  else
  {
    LddStatusReturn = Os_KernSchedule();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetTaskID                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetTaskID() system call                **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetTaskID                               **
*******************************************************************************/
StatusType Os_SystemCallGetTaskID(TaskRefType TaskID)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack((uint32)TaskID, (uint32)0, (uint32)0, \
                                                          (uint32)0, (uint32)0, (uint32)Os_KernGetTaskID);
  }
  else
  {
    LddStatusReturn = Os_KernGetTaskID(TaskID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallGetTaskState                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetTaskState() system call             **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetTaskState                            **
*******************************************************************************/
StatusType Os_SystemCallGetTaskState(TaskType TaskID, TaskStateRefType State)
{
  Os_OldLevel_T LddOldIntVal;
  StatusType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(TaskID, (uint32)State, (uint32)0, \
                                                             (uint32)0, (uint32)0, (uint32)Os_KernGetTaskState);
  }
  else
  {
    LddStatusReturn = Os_KernGetTaskState(TaskID, State);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}
#endif /* (OS_TASK == STD_ON) */

#if (OS_MULTICORE == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallGetCoreID                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for GetCoreID() system call                **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetCoreID                               **
*******************************************************************************/
CoreIdType Os_SystemCallGetCoreID(void)
{
  Os_OldLevel_T LddOldIntVal;
  CoreIdType LddCoreID = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddCoreID = (StatusType)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, \
                                                          (uint32)0, (uint32)0, (uint32)Os_KernGetCoreID);
  }
  else
  {
    LddCoreID = Os_KernGetCoreID();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddCoreID;
}
#endif /* End of if (OS_MULTICORE == STD_ON) */

#if (OS_APPLICATION == STD_ON)
/*******************************************************************************
** Function Name        : Os_SystemCallIocRead                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocRead() system call                  **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernGetCoreID                               **
*******************************************************************************/
Std_ReturnType Os_SystemCallIocRead(uint32 IocID, P2VAR(uint32, AUTOMATIC, OS_VAR) data[])
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(IocID, (uint32)data, (uint32)0, \
                                                                  (uint32)0, (uint32)0, (uint32)Os_KernIocRead);
  }
  else
  {
    LddStatusReturn = Os_KernIocRead(IocID, (uint32 **)data);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallIocWrite                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocWrite() system call                 **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIocWrite                                **
*******************************************************************************/
Std_ReturnType Os_SystemCallIocWrite(uint32 IocID, CONSTP2CONST(uint32, AUTOMATIC, OS_CONST) data[])
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(IocID, (uint32)data, (uint32)0, \
                                                                (uint32)0, (uint32)0, (uint32)Os_KernIocWrite);
  }
  else
  {
    LddStatusReturn = Os_KernIocWrite(IocID, (const uint32* const*)data);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallIocReceive                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocReceive() system call               **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIocReceive                              **
*******************************************************************************/
Std_ReturnType Os_SystemCallIocReceive(uint32 IocID, P2VAR(uint32, AUTOMATIC, OS_VAR) data[])
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(IocID, (uint32)data, (uint32)0, \
                                                             (uint32)0, (uint32)0, (uint32)Os_KernIocReceive);
  }
  else
  {
    LddStatusReturn = Os_KernIocReceive(IocID, data);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallIocSend                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocSend() system call                  **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIocSend                                 **
*******************************************************************************/
Std_ReturnType Os_SystemCallIocSend(uint32 IocID, CONSTP2CONST(uint32, AUTOMATIC, OS_CONST) data[])
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(IocID, (uint32)data, (uint32)0, \
                                                                       (uint32)0, (uint32)0, (uint32)Os_KernIocSend);
  }
  else
  {
    LddStatusReturn = Os_KernIocSend(IocID, (const uint32* const*)data);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallIocEmptyQueue                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocEmptyQueue() system call            **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIocEmptyQueue                           **
*******************************************************************************/
Std_ReturnType Os_SystemCallIocEmptyQueue(uint32 IocID)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(IocID, (uint32)0, (uint32)0, \
                                                              (uint32)0, (uint32)0, (uint32)Os_KernIocEmptyQueue);
  }
  else
  {
    LddStatusReturn = Os_KernIocEmptyQueue(IocID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);

  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallIocPullCB                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for IocPullCB() system call                **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernIocPullCB                               **
*******************************************************************************/
void Os_SystemCallIocPullCB(P2FUNC(void, OS_CONST, pIocPullCB) (void), ApplicationType recvAppID)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack((uint32)pIocPullCB, recvAppID, (uint32)0, \
                                                     (uint32)0, (uint32)0, (uint32)Os_KernIocPullCB);
  }
  else
  {
    Os_KernIocPullCB(pIocPullCB, recvAppID);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}
#endif /* (OS_APPLICATION == STD_ON) */
#if ((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_PERIPHERAL == STD_ON))
/*******************************************************************************
** Function Name        : Os_SystemCallReadPeripheral8                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReadPeripheral8() system call          **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernReadPeripheral8                         **
*******************************************************************************/
Std_ReturnType Os_SystemCallReadPeripheral8(AreaIdType Area, \
                      P2CONST(uint8, AUTOMATIC, OS_CONST) Address, \
                      uint8* Readvalue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)Readvalue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernReadPeripheral8);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernReadPeripheral8(Area, Address, Readvalue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallReadPeripheral16                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReadPeripheral16() system call         **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernReadPeripheral16                        **
*******************************************************************************/
Std_ReturnType Os_SystemCallReadPeripheral16(AreaIdType Area, \
                      P2CONST(uint16, AUTOMATIC, OS_CONST) Address, \
                      uint16* Readvalue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)Readvalue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernReadPeripheral16);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernReadPeripheral16(Area, Address, Readvalue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallReadPeripheral32                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReadPeripheral32() system call         **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernReadPeripheral32                        **
*******************************************************************************/
Std_ReturnType Os_SystemCallReadPeripheral32(AreaIdType Area, \
                      P2CONST(uint32, AUTOMATIC, OS_CONST) Address, \
                      uint32* Readvalue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)Readvalue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernReadPeripheral32);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernReadPeripheral32(Area, Address, Readvalue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallWritePeripheral8                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for WritePeripheral8() system call         **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernWritePeripheral8                        **
*******************************************************************************/
Std_ReturnType Os_SystemCallWritePeripheral8(AreaIdType Area, \
                      P2VAR(uint8, AUTOMATIC, OS_VAR) Address, \
                      uint8 WriteValue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)WriteValue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernWritePeripheral8);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernWritePeripheral8(Area, Address, WriteValue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallWritePeripheral16                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for WritePeripheral16() system call        **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernWritePeripheral16                       **
*******************************************************************************/
Std_ReturnType Os_SystemCallWritePeripheral16(AreaIdType Area, \
                      P2VAR(uint16, AUTOMATIC, OS_VAR) Address, \
                      uint16 WriteValue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)WriteValue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernWritePeripheral16);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernWritePeripheral16(Area, Address, WriteValue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallWritePeripheral32                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for WritePeripheral32() system call        **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernWritePeripheral32                       **
*******************************************************************************/
Std_ReturnType Os_SystemCallWritePeripheral32(AreaIdType Area, \
                      P2VAR(uint32, AUTOMATIC, OS_VAR) Address, \
                      uint32 WriteValue)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, WriteValue, (uint32)0, \
                                                                                      (uint32)0, (uint32)Os_KernWritePeripheral32);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernWritePeripheral32(Area, Address, WriteValue);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallModifyPeripheral8                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ModifyPeripheral8() system call        **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernModifyPeripheral8                       **
*******************************************************************************/
Std_ReturnType Os_SystemCallModifyPeripheral8(AreaIdType Area, \
                      P2VAR(uint8, AUTOMATIC, OS_VAR) Address, \
                      uint8 Clearmask, uint8 Setmask)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)Clearmask, (uint32)Setmask, \
                                                                               (uint32)0, (uint32)Os_KernModifyPeripheral8);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernModifyPeripheral8(Area, Address, Clearmask, Setmask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallModifyPeripheral16                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ModifyPeripheral16() system call       **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernModifyPeripheral16                      **
*******************************************************************************/
Std_ReturnType Os_SystemCallModifyPeripheral16(AreaIdType Area, \
                      P2VAR(uint16, AUTOMATIC, OS_VAR) Address, \
                      uint16 Clearmask, uint16 Setmask)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, (uint32)Clearmask, (uint32)Setmask, \
                                                                         (uint32)0, (uint32)Os_KernModifyPeripheral16);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernModifyPeripheral16(Area, Address, Clearmask, Setmask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}

/*******************************************************************************
** Function Name        : Os_SystemCallModifyPeripheral32                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ModifyPeripheral32() system call       **
**                        in OS-ApplicationRunning mode                       **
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
** Return parameter     : Std_ReturnType                                      **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_KernModifyPeripheral32                      **
*******************************************************************************/
Std_ReturnType Os_SystemCallModifyPeripheral32(AreaIdType Area, \
                      P2VAR(uint32, AUTOMATIC, OS_VAR) Address, \
                      uint32 Clearmask, uint32 Setmask)
{
  Os_OldLevel_T LddOldIntVal;
  Std_ReturnType LddStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    LddStatusReturn = (StatusType)Os_CallFuncKernelStack(Area, (uint32)Address, Clearmask, Setmask, \
                                                                         (uint32)0, (uint32)Os_KernModifyPeripheral32);
  }
  else
  {
    LddStatusReturn = (StatusType)Os_KernModifyPeripheral32(Area, Address, Clearmask, Setmask);
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
  return LddStatusReturn;
}
#endif /* (OS_PERIPHERAL == STD_ON) */

/*******************************************************************************
** Function Name        : Os_SystemCallReturnKernelStack                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReturnKernelStack() system call        **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_ReturnKernelStack                           **
*******************************************************************************/
void Os_SystemCallReturnKernelStack(void)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, (uint32)0, (uint32)0, (uint32)Os_ReturnKernelStack);
  }
  else
  {
    /* polyspace +1 MISRA-C3:2.2[justified:low] "The content of external API which will be called in assembly"*/
    Os_ReturnKernelStack();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}

/*******************************************************************************
** Function Name        : Os_SystemCallReturnNTISRKernelStack                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Function for ReturnNTISRKernelStack() system call   **
**                        in OS-ApplicationRunning mode                       **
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
**                             Os_GucNestingCAT2ISR, Os_GucInKernel           **
**                        Function(s) invoked    :                            **
**                             Os_CallFuncKernelStack,                        **
**                             OS_DISABLE_AND_SAVE_INTERRUPTS,                **
**                             OS_RESTORE_INTERRUPTS,                         **
**                             Os_ReturnNTISRKernelStack                      **
*******************************************************************************/
void Os_SystemCallReturnNTISRKernelStack(void)
{
  Os_OldLevel_T LddOldIntVal;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LddOldIntVal = OS_DISABLE_AND_SAVE_INTERRUPTS();
  if((Os_GucNestingCAT2ISR[OS_CORE_ID] != OS_ZERO) && (Os_GucInKernel[OS_CORE_ID] == OS_ZERO))
  {
    (void)Os_CallFuncKernelStack((uint32)0, (uint32)0, (uint32)0, (uint32)0, (uint32)0, (uint32)Os_ReturnNTISRKernelStack);
  }
  else
  {
    /* polyspace +1 MISRA-C3:2.2[justified:low] "The content of external API which will be called in assembly"*/
    Os_ReturnNTISRKernelStack();
  }
  OS_RESTORE_INTERRUPTS(LddOldIntVal);
}
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:11.1 [Justified:Low] "To meet the system call interface" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "To meet the system call interface" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "To meet system call interface" */
/* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

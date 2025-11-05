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
**  SRC-MODULE: Os_Application.c                                              **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of  Os-Application and Protection functionality     **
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
** 1.5.0     26-Apr-2023   SH.Yoo           Jira CP44-2247                    **
**                                          Jira CP44-2028                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.3     23-Dec-2021   DatNXT           R44-Redmine #22670                **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.1.0     20-Apr-2021   Thao             R44-Redmine #17907                **
** 1.0.6.0   23-Mar-2021   Thao             Redmine #18032                    **
** 1.0.5     16-Sep-2020   Thao             R44-Redmine #13485 Produce panic  **
**                                          if restart of Os application      **
**                                          without restart task configured   **
** 1.0.4     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
**                                          R44-Redmine #12870                **
** 1.0.3     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Fixed Misra-C 8.5, 10.3, 16.1     **
**                                          Add comment for Misra-C D4.5,17.2 **
** 1.0.2     14-Aug-2020   Thao             R44-Redmine #13463                **
**                                          Add SRS Traceability              **
** 1.0.1     31-Apr-2020   DanhDC1          #13426  Check NULL_PTR            **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-begin MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_Ram.h"               /* Os Ram header file */
#include "Os_Error.h"             /* Os Error header file */

#if ((OS_APPLICATION == STD_ON) || (OS_MEMORY_PROTECTION == STD_ON))
#include "Os_Application.h"       /* Os Application header file */
#endif
#include "Os_SystemCallTable.h"
#if (OS_TASK == STD_ON)
#include "Os_Task.h"              /* Os Task header File */
#endif
#if (OS_ALARM == STD_ON)
#include "Os_Alarm.h"             /* Os Alarm header File */
#endif
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"  /* Os TimerProtection header file */
#endif
#if (OS_SCHEDTABLE == STD_ON)
#include "Os_SchedTable.h"
#endif
#if (OS_RESOURCE == STD_ON)
#include "Os_Resource.h"          /* Os Resource header file */
#endif
#include "Os_Multicore.h"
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
#define APPLICATION_TERMINATING \
                          ((ApplicationStateType)(0x80u|APPLICATION_TERMINATED))

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if (OS_SCALABILITY_CLASS >= OS_SC3)
static FUNC(ObjectAccessType, OS_CODE) Os_CheckObjectAccessService(
   ApplicationType ApplID, ObjectTypeType ObjectType, ObjectTypeIndex ObjectID);
#endif

/*******************************************************************************
** Function Name        : Os_KernGetApplicationID                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service returns the ID of running application  **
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
** Return parameter     : ApplicationType                                     **
**                        - 0 ~ OS_APPLICATION_COUNT - 1 : No error           **
**                        - INVALID_OSAPPLICATION : Interrupts are disabled   **
**                          by user or it is called from wrong context        **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_APPLICATION == STD_ON)
FUNC(ApplicationType, OS_CODE) Os_KernGetApplicationID(void)
{
  StatusType LenStatusReturn;
  ApplicationType LenApplicationType;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get Core Id*/
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(GETAPPLICATIONID, LenStatusReturn);

  if(LenStatusReturn == E_OK)
  {
    /* polyspace +1 MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */   
    LenApplicationType = Os_GddAppId[OS_CORE_ID];
  }
  else
  {
    LenApplicationType = INVALID_OSAPPLICATION;
  }

  return LenApplicationType;
} /* End of GetApplicationID(void) */
#endif /* End of #if (OS_APPLICATION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernGetCurrentApplicationID                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service returns the ID of running application  **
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
** Return parameter     : ApplicationType                                     **
**                        - 0 ~ OS_APPLICATION_COUNT - 1 : No error           **
**                        - INVALID_OSAPPLICATION : Error                     **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId, Os_GaaApplication, Os_GddCurAppId      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_APPLICATION == STD_ON)
FUNC(ApplicationType, OS_CODE) Os_KernGetCurrentApplicationID(void)
{
  StatusType LenStatusReturn;
  ApplicationType LenApplicationType;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get Core Id*/
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(GETCURRENTAPPLICATIONID, LenStatusReturn);

  /* Check whether status return is E_OK */
  if(LenStatusReturn == E_OK)
  {
  #if (OS_TRUSTED_FUNC_COUNT != OS_PRE_ZERO)
  /* Check the caller is within a CallTrustedFunction() call */
  if(Os_GaaApplication[Os_GddAppId[OS_CORE_ID]].ddState == \
                      APPLICATION_HAS_CALLTRUSTEDFUNC)
  {
    /* The application id where the caller is currently excuting */
    LenApplicationType = Os_GddCurAppId[OS_CORE_ID];
  }
  else
  #endif
    {
      /* The application id is equal to GetApplicationID() */
      LenApplicationType = Os_GddAppId[OS_CORE_ID];
    } /* End of else */
  } /* @end of (LenStatusReturn == E_OK) */
  else
  {
    /* There is an error and set INVALID_OSAPPLICATION to LenApplicationType */
    LenApplicationType = INVALID_OSAPPLICATION;
  }

  /* Return the Status */
  return LenApplicationType;
} /* End of GetCurrentApplicationID(void) */
#endif /* End of #if (OS_APPLICATION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernAllowAccess                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service checks if access is to be granted for  **
**                        application                                         **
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
** Return parameter     : StatusType                                          **
**                        - E_OK : No errors                                  **
**                        - E_OS_DISABLEDINT : Interrupts are disabled by user**
**                        - E_OS_CALLEVEL : It is called from wrong context   **
**                        - E_OS_STATE : The OS-Application of the caller is  **
**                          in the wrong state                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaApplication, Os_GddAppId                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_EnableAppInterrupts()                            **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(StatusType, OS_CODE) Os_KernAllowAccess(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;
  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Get Core Identifier */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(ALLOWACCESS, LenStatusReturn);
  /* Check if Application is already Accessible */
  OS_CHECK_APPLICATION_STATE(LenStatusReturn);
  if(LenStatusReturn == E_OK)
  {
    /* Update state with Accessible */
    Os_GaaApplication[Os_GddAppId[OS_CORE_ID]].ddState =
                                                       APPLICATION_ACCESSIBLE;
    #if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
    /* Enable interrupts belonging to the application */
    Os_EnableAppInterrupts();
    #endif
  }
  #if (OS_STATUS == EXTENDED)
  else
  {
    /* Store service Id of AllowAccess */
    OS_STORE_SERVICE(OSServiceId_AllowAccess);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif
  /* Return the Status */
  return (LenStatusReturn);
} /* End of AllowAccess(void) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernGetApplicationState                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service is used to get the application state   **
**                        from the given Application ID                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Application    The OS-Application from which the    **
**                                       state is requested                   **
**                                       (range : 0 ~ OS_APPLICATION_COUNT -  **
**                                        1)                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Value          The current state of the application **
**                                       (range : APPLICATION_ACCESSIBLE,     **
**                                                APPLICATION_RESTARTING,     **
**                                                APPLICATION_TERMINATED)     **
**                                                                            **
** Return parameter     : StatusType                                          **
**                        - E_OK : No errors                                  **
**                        - E_OS_DISABLEDINT : Interrupts are disabled by user**
**                        - E_OS_CALLEVEL : It is called from wrong context   **
**                        - E_OS_ID : <Application> is not valid              **
**                        - E_OS_PARAM_POINTER : Value is a NULL_PTR          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaApplication                                   **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendGetApplicationState(),                       **
**                        Os_DoGetApplicationState()                          **
*******************************************************************************/

#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(StatusType, OS_CODE) Os_KernGetApplicationState(
                     ApplicationType Application, ApplicationStateRefType Value)
{
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;

  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(GETAPPLICATIONSTATE, LenStatusReturn);
  /* Check whether Application is greater than number of Application count */
  OS_CHECK_APPL_ID_ERROR(Application, LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(Value, LenStatusReturn);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    /* Check if new task belongs to same core */
    if (Os_GaaStaticApplication[Application].ddCoreID != OS_CORE_ID)
    {
      Os_SendGetApplicationState(Application, Value);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      Os_DoGetApplicationState(Application, Value);
    }
  }
  #if (OS_STATUS == EXTENDED)
  else
  {
    /* Store service ID of GetApplicationState */
    OS_STORE_SERVICE(OSServiceId_GetApplicationState);
    /* Store the parameter 1 - Application */
    OS_STORE_PARAM1_APPLICATION(Application);
    /* Store the parameter 2 - Value */
    OS_STORE_PARAM2_APPVALUEREF(Value);
    /* Call Error Hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #endif /* End of if (OS_STATUS == EXTENDED) */
  /* Return the value */
  return (LenStatusReturn);
} /* End of GetApplicationState(ApplicationType Application,
   *ApplicationStateRefType Value) */

#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_DoGetApplicationState                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the Applcation state           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Application    The OS-Application from which the    **
**                                       state is requested                   **
**                                       (range : 0 ~ OS_APPLICATION_COUNT -  **
**                                        1)                                  **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Value          The current state of the application **
**                                       (range : APPLICATION_ACCESSIBLE,     **
**                                                APPLICATION_RESTARTING,     **
**                                                APPLICATION_TERMINATED)     **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : Application and Value should be checked             **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaApplication                                   **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/

#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(void, OS_CODE) Os_DoGetApplicationState(ApplicationType Application,
                                                  ApplicationStateRefType Value)
{
  /* polyspace +2 CERT-C:ARR30-C [Not a defect:Low] "The LulObjectMask variable has been assigned value before used" */
  /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "ptr Value have been checked before using" */
  *Value = Os_GaaApplication[Application].ddState & (ApplicationStateType)0x0F;

}
#endif

/*******************************************************************************
** Function Name        : Os_KernCheckISRMemoryAccess                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service checks if a memory region is write/    **
**                        read/execute accessible and also returns information**
**                        if the memory region is part of the stack space.    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ISRID    CAT2 ISR reference                         **
**                                 (range : OS_TASK_COUNT + OS_CORE_COUNT ~   **
**                                          OS_TASK_COUNT + OS_CORE_COUNT     **
**                                          + OS_CAT2_ISR_COUNT - 1)          **
**                        Address  Start of memory area                       **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                        Size     Size of memory area                        **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                        - OS_READ_ONLY                                      **
**                        - OS_READ_WRITE                                     **
**                        - OS_EXECUTE                                        **
**                        - NO_ACCESS : Interrupts are disabled by user or    **
**                                      It is called from wrong context or    **
**                                      <IsrID> is not valid                  **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckMemoryAccessService()                       **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(AccessType, OS_CODE) Os_KernCheckISRMemoryAccess(ISRType ISRID,
                            MemoryStartAddressType Address, MemorySizeType Size)
{
  AccessType LenAccessReturn;
  StatusType LenStatusReturn;

  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Set Eccess Return to NO_ACCESS */
  LenAccessReturn = NO_ACCESS;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CHECKISRMEMORYACCESS, LenStatusReturn);
  /* Check whether ISRID is correct */
  OS_CHECK_ISR_ID_ERROR(ISRID, &LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(Address, LenStatusReturn);

  /* Check if LenAccessReturn is ACCESS */
  if (LenStatusReturn == E_OK)
  {
    /* Call Os_CheckMemoryAccessService */
    LenAccessReturn = Os_CheckMemoryAccessService((ObjectTypeType)ISRID,
                                                                 Address, Size);
  }
  /* Return the Status */
  return (LenAccessReturn);
} /* End of CheckISRMemoryAccess(ISRType ISRID, MemoryStartAddressType Address,
   *MemorySizeType Size) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernCheckTaskMemoryAccess                        **
**                                                                            **
** Service ID           : OSServiceId_CheckTaskMemoryAccess                   **
**                                                                            **
** Description          : This service checks if a memory region is write/    **
**                        read/execute accessible and also returns information**
**                        if the memory region is part of the stack space.    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID   Task reference                             **
**                                 (range : 0 ~ OS_TASK_COUNT                 **
**                                              + OS_CORE_COUNT - 1)          **
**                        Address  Start of memory area                       **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                        Size     Size of memory area                        **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                        - OS_READ_ONLY                                      **
**                        - OS_READ_WRITE                                     **
**                        - OS_EXECUTE                                        **
**                        - NO_ACCESS : Interrupts are disabled by user or    **
**                                      It is called from wrong context or    **
**                                      <TaskID> is not valid                 **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckMemoryAccessService()                       **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(AccessType, OS_CODE) Os_KernCheckTaskMemoryAccess(TaskType TaskID,
                            MemoryStartAddressType Address, MemorySizeType Size)
{
  AccessType LenAccessReturn;
  StatusType LenStatusReturn;

  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Set Eccess Return to NO_ACCESS */
  LenAccessReturn = NO_ACCESS;

  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CHECKTASKMEMORYACCESS, LenStatusReturn);
  /* Check whether TaskID is correct */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(Address, LenStatusReturn);

  /* Check if LenStatusReturn is E_OK */
  if (LenStatusReturn == E_OK)
  {
    /* Call Os_CheckMemoryAccessService */
    LenAccessReturn = Os_CheckMemoryAccessService((ObjectTypeType)TaskID,
      Address, Size);
  }
  /* Return the Status */
  return (LenAccessReturn);
} /* End of CheckTaskMemoryAccess(TaskType TaskID, MemoryStartAddressType
   *Address, MemorySizeType Size) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernCheckObjectAccess                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service checks whether access can be granted   **
**                        to the application for the specified Object         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ApplID      OS-Application identifier               **
**                                    (range : 0 ~ OS_APPLICATION_COUNT - 1)  **
**                        ObjectType  Type of the following parameter         **
**                                    (range : OBJECT_TASK, OBJECT_ISR,       **
**                                     OBJECT_ALARM, OBJECT_RESOURCE,         **
**                                     OBJECT_COUNTER, OBJECT_SCHEDULETABLE)  **
**                        ObjectID    The object to be examined               **
**                                    (range : 0 ~ 0xFFFFFFFF)                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : ObjectAccessType                                    **
**                        - ACCESS: If the ApplID has access to the object    **
**                        - NO_ACCESS: If the ApplID has no access to the     **
**                                     object or Interrupts are disabled by   **
**                                     user or It is called from wrong        **
**                                     context or <ApplID> or <ObjectType>    **
**                                     is not valid                           **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckObjectAccessService()                       **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
FUNC(ObjectAccessType, OS_CODE) Os_KernCheckObjectAccess(ApplicationType ApplID,
                            ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  ObjectAccessType LenObjReturn;
  StatusType LenStatusReturn;

  /* Set Return status to NO_ACCESS */
  LenObjReturn = NO_ACCESS;
  /* Set Status Return to E_OK */
  LenStatusReturn = E_OK;

  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CHECKOBJECTACCESS, LenStatusReturn);
  /* Check whether Application is greater than number of Application count */
  OS_CHECK_OBJ_ACCESS_APPL_ID_ERROR(ApplID, LenStatusReturn);
  /* Check whether ObjectType is correct */
  OS_CHECK_OBJECT_TYPE_ERROR(ObjectType, LenStatusReturn);

  /* Check if LenStatusReturn is ACCESS or not */
  if (LenStatusReturn == E_OK)
  {
    /* Invoke Os_CheckObjectAccessService */
    LenObjReturn = Os_CheckObjectAccessService(ApplID, ObjectType, ObjectID);
  }
  /* Return the value */
  return (LenObjReturn);
} /* End of CheckObjectAccess(ApplicationType ApplID, ObjectTypeType ObjectType,
   *ObjectTypeIndex ObjectID) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_CheckObjectAccessService                         **
**                                                                            **
** Service ID           : OSServiceId_CheckObjectAccess                       **
**                                                                            **
** Description          : This Service checks whether access can be granted   **
**                        to the application for the specified Object         **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ApplID      OS-Application identifier               **
**                                    (range : 0 ~ OS_APPLICATION_COUNT - 1)  **
**                        ObjectType  Type of the following parameter         **
**                                    (range : OBJECT_TASK, OBJECT_ISR,       **
**                                     OBJECT_ALARM, OBJECT_RESOURCE,         **
**                                     OBJECT_COUNTER, OBJECT_SCHEDULETABLE)  **
**                        ObjectID    The object to be examined               **
**                                    (range : 0 ~ 0xFFFFFFFF)                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : ObjectAccessType                                    **
**                        - ACCESS: If the ApplID has access to the object    **
**                        - NO_ACCESS: If the ApplID has no access to the     **
**                                     object or <ObjectID> is not valid      **
**                                                                            **
** Preconditions        : StartOS() function should be called,                **
**                        ApplID and ObjectType should be checked             **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask, Os_GaaStaticAlarm                 **
**                        Os_GaaResourceTable, Os_GaaStaticCounter            **
**                        Os_GaaStaticSchedTable, Os_GaaStaticApplication     **
**                        Os_GaaApplication                                   **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckObjIDError()                                **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
static FUNC(ObjectAccessType, OS_CODE) Os_CheckObjectAccessService(
    ApplicationType ApplID, ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  P2CONST(Tdd_Os_Application, AUTOMATIC, OS_CONST) LpStaticApplication;
  StatusType LenStatusReturn;
  ObjectAccessType LenAccessReturn;
  uint32 LulMask;
  uint32 LulObjectMask;
  ApplicationType LddObjAppId;
  #if (OS_SCHEDTABLE == STD_ON)
  AlarmType LddAlarmIndex;
  #endif
  LddObjAppId = OS_INVALID_VALUE;
  LenAccessReturn = NO_ACCESS;
  LenStatusReturn = E_OK;

  /* Check whether ObjectID is correct */
  if(ObjectType == OBJECT_TASK)
  {
    /* polyspace-begin MISRA-C3:14.3 CWE:571 [Not a defect:Low] "Number of core and task can be configured" */
    /* polyspace +2 DEFECT:USELESS_IF [Not a defect:Low] "Number of core can be configured" */
    if(((ObjectID) >= (Os_Task_Count + Os_Core_Count))
                                                 || (ObjectID < Os_Core_Count))
    /* polyspace-end MISRA-C3:14.3 CWE:571 [Not a defect:Low] "Number of core and task can be configured" */
    {
      LenStatusReturn = E_OS_ID;
    }
  }
  else
  {
    LenStatusReturn = Os_CheckObjIDError(ObjectType, ObjectID);
  }

  /* Check if LenStatusReturn is ACCESS or not */
  if (LenStatusReturn == E_OK)
  {
    LpStaticApplication = &Os_GaaStaticApplication[ApplID];
    /* Even TRUSTED does not have access to all the objects as per OS448
     *   thus a check is not incorporated.*/
    /* Calculate Mask for the Application ID */
    LulMask = LpStaticApplication->ulAppMask;
    /* polyspace-begin MISRA-C3:16.6 [Not a defect:Low] "The LulObjectMask value initialized when all of option off" */
    /* polyspace-begin MISRA-C3:16.1 [Not a defect:Low] "The LulObjectMask value initialized when all of option off" */
    switch (ObjectType)
    {
      #if (OS_TASK == STD_ON)
      case OBJECT_TASK:
        /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] "ObjectID have been checked before using" */
        /* Get the ObjectMask in Local variable */
        LulObjectMask = Os_GaaStaticTask[ObjectID].ddAppAccesMask;
        /* Copy the AppId of the requested object in local */
        LddObjAppId = Os_GaaStaticTask[ObjectID].ddAppId;
        break;
      #endif /* End of if (OS_TASK == STD_ON) */

      #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
      case OBJECT_ISR: /* If the Type is ISR grant the access */
        LulObjectMask = OS_FULLACCESS;
        LddObjAppId = Os_GaaStaticTask[ObjectID].ddAppId;
        break;
      #endif

      #if (OS_ALARM == STD_ON)
      case OBJECT_ALARM:
        /* Get the ObjectMask in Local variable */
        LulObjectMask = Os_GaaStaticAlarm[ObjectID].ddAppAccesMask;
        /* Copy the AppId of the requested object in local */
        LddObjAppId = Os_GaaStaticAlarm[ObjectID].ddAppId;
        break;

      #endif /* End of if (OS_ALARM == STD_ON) */
      #if (OS_RESOURCE == STD_ON)
      case OBJECT_RESOURCE:
        /* Get the ObjectMask in Local variable*/
        LulObjectMask = Os_GaaResourceTable[ObjectID].ddAppAccesMask;
        /* Copy the AppId of the requested object in local */
        LddObjAppId = Os_GaaResourceTable[ObjectID].ddAppId;
        break;

      #endif /* End of if (OS_RESOURCE == STD_ON) */
      #if (OS_COUNTER == STD_ON)
      case OBJECT_COUNTER:
        /* Get the ObjectMask in Local variable */
        LulObjectMask = Os_GaaStaticCounter[ObjectID].ddAppAccesMask;
        /* Copy the AppId of the requested object in local */
        LddObjAppId = Os_GaaStaticCounter[ObjectID].ddAppId;
        break;

      #endif /* End of if (OS_COUNTER == STD_ON) */
      #if (OS_SCHEDTABLE == STD_ON)
      case OBJECT_SCHEDULETABLE:
        /* Get the index of the alarm structure */
        LddAlarmIndex = Os_GaaStaticSchedTable[ObjectID].ddAlarmIndex;
        /* polyspace-end MISRA-C3:D4.14 [Justified:Low] "ObjectID have been checked before using" */
        /* Get the mask from the alarm structure in local
         *   variable */
        LulObjectMask = Os_GaaStaticAlarm[LddAlarmIndex].ddAppAccesMask;
        /* Copy the AppId of the requested object in local */
        LddObjAppId = Os_GaaStaticAlarm[LddAlarmIndex].ddAppId;
        break;

      #endif /* End of if (OS_SCHEDTABLE == STD_ON) */
      default:         LulObjectMask = OS_ZERO;
        break;
    } /* End of switch (ObjectType) */
    /* polyspace-end MISRA-C3:16.1 [Not a defect:Low] "The LulObjectMask value initialized when all of option off" */
    /* polyspace-end MISRA-C3:16.6 [Not a defect:Low] "The LulObjectMask value initialized when all of option off" */

    /* Check if Access can be granted */
    if (LddObjAppId == ApplID)
    {
        LenAccessReturn = ACCESS;
    }
    /* polyspace +7 CERT-C:ARR30-C [Not a defect:Low] "The LulObjectMask variable has been assigned value before used" */
    /* polyspace +7 MISRA-C3:14.3 [Not a defect:Low] "The LulObjectMask variable has been assigned value before used" */
    /* polyspace +7 MISRA-C3:2.1 [Not a defect:Low] "The LulObjectMask variable has been assigned value before used" */
    /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "LulObjectMask has been assigned value before used " */
    /* polyspace-begin MISRA-C3:18.1 [Not a defect:Low] "LddObjAppId has been assigned valid value before used" */
    /* polyspace +7 CWE:119,125,131 DEFECT:OUT_BOUND_ARRAY [Justified:Low] "LulIndex is always within bounds" */
    else if (((LulObjectMask & LulMask) != OS_FALSE) &&
        (Os_GaaApplication[LddObjAppId].ddState == APPLICATION_ACCESSIBLE))
    /* polyspace-end MISRA-C3:18.1 [Not a defect:Low] "LddObjAppId has been assigned valid value before used" */
    /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "LulObjectMask has been assigned value before used " */
    {
      /* Grant the access */
      LenAccessReturn = ACCESS;
    }
    else
    {
      /* Grant No Access */
      LenAccessReturn = NO_ACCESS;
    }
  } /* End of if (LenStatusReturn == ACCESS) */
  /* Return the value */
  return (LenAccessReturn);
} /* End of Os_CheckObjectAccessService(ApplicationType ApplID, ObjectTypeType
   *ObjectType, ObjectTypeIndex ObjectID) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernCheckObjectOwnership                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service returns owner of the Object            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ObjectType  Type of the following parameter         **
**                                    (range : OBJECT_TASK, OBJECT_ISR,       **
**                                     OBJECT_ALARM, OBJECT_RESOURCE,         **
**                                     OBJECT_COUNTER, OBJECT_SCHEDULETABLE)  **
**                        ObjectID    The object to be examined               **
**                                    (range : 0 ~ 0xFFFFFFFF)                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : ApplicationType                                     **
**                        - 0 ~ OS_APPLICATION_COUNT - 1                      **
**                        - INVALID_OSAPPLICATION :                           **
**                            Interrupts are disabled by user or              **
**                            It is called from wrong context or              **
**                            <ObjectType> is not valid                       **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask, Os_GaaStaticAlarm                 **
**                        Os_GaaResourceTable, Os_GaaStaticCounter            **
**                        Os_GaaStaticSchedTable                              **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_CheckObjIDError()                                **
*******************************************************************************/
#if (OS_APPLICATION == STD_ON)
FUNC(ApplicationType, OS_CODE) Os_KernCheckObjectOwnership(
                            ObjectTypeType ObjectType, ObjectTypeIndex ObjectID)
{
  StatusType LenStatusReturn;
  ApplicationType LddApplicationID;
  #if (OS_SCHEDTABLE == STD_ON)
  AlarmType LddAlarmIndex;
  #endif
  LenStatusReturn = E_OK;

  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Set Return status to Invalid OS-Application */
  LddApplicationID = INVALID_OSAPPLICATION;
  /* Check whether ObjectID is correct */
  if(ObjectType == OBJECT_TASK)
  {
    /* polyspace-begin MISRA-C3:14.3 CWE:571 [Not a defect:Low] "Number of core and task can be configured" */
    /* polyspace-begin DEFECT:USELESS_IF [Not a defect:Low] "Number of core can be configured" */
    if(((ObjectID) >= (Os_Task_Count + Os_Core_Count))
                                                 || (ObjectID < Os_Core_Count))
    /* polyspace-end DEFECT:USELESS_IF [Not a defect:Low] "Number of core can be configured" */
    /* polyspace-end MISRA-C3:14.3 CWE:571 [Not a defect:Low] "Number of core and task can be configured" */
    {
      LenStatusReturn = E_OS_ID;
    }
  }
  else
  {
    LenStatusReturn = Os_CheckObjIDError(ObjectType, ObjectID);
  }
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CHECKOBJECTOWNERSHIP, LenStatusReturn);
  /* Check whether ObjectType is correct */
  OS_CHECK_OBJECT_TYPE_ERROR(ObjectType, LenStatusReturn);
  /* Check if LenStatusReturn is E_OK or not */
  if(LenStatusReturn == E_OK)
  {
    switch (ObjectType)
    {
      case OBJECT_TASK:
      case OBJECT_ISR:
        /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] "ObjectID have been checked before using" */
        /* Get the application Id from the structure */
        LddApplicationID = Os_GaaStaticTask[ObjectID].ddAppId;
        break;

        #if (OS_ALARM == STD_ON)
      case OBJECT_ALARM:
        /* Get the application Id from the structure */
        LddApplicationID = Os_GaaStaticAlarm[ObjectID].ddAppId;
        break;

        #endif /* End of if (OS_ALARM == STD_ON) */
        #if (OS_RESOURCE == STD_ON)
      case OBJECT_RESOURCE:
        /* Get the application Id from the structure */
        LddApplicationID = Os_GaaResourceTable[ObjectID].ddAppId;
        break;

        #endif /* End of if (OS_RESOURCE == STD_ON) */
        #if (OS_COUNTER == STD_ON)
      case OBJECT_COUNTER:
        /* Get the application Id from the structure */
        LddApplicationID = Os_GaaStaticCounter[ObjectID].ddAppId;
        break;

        #endif /* End of if (OS_COUNTER == STD_ON) */
        #if (OS_SCHEDTABLE == STD_ON)
      case OBJECT_SCHEDULETABLE:
        /* Get the Alarm index from the structure */
        LddAlarmIndex = Os_GaaStaticSchedTable[ObjectID].ddAlarmIndex;
        /* polyspace-end MISRA-C3:D4.14 [Justified:Low] "ObjectID have been checked before using" */
        /* Get the application Id from the structure */
        LddApplicationID = Os_GaaStaticAlarm[LddAlarmIndex].ddAppId;
        break;

        #endif /* End of if (OS_SCHEDTABLE == STD_ON) */
      default:
        /* Do Nothing */
        break;
    } /* End of switch (ObjectType) */
  }
  return (LddApplicationID);
} /* End of CheckObjectOwnership(ObjectTypeType ObjectType, ObjectTypeIndex
   *ObjectID) */
#endif /* End of #if (OS_APPLICATION == STD_ON) */

/*******************************************************************************
** Function Name        : Os_DoTerminateApplication                           **
**                                                                            **
** Service ID           : OSServiceId_TerminateApplication                    **
**                                                                            **
** Description          : This Service Terminates the specified application   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Application   The identifier of the OS-Application  **
**                                      to be terminated. If the caller       **
**                                      belongs to <Application> the call     **
**                                      results in a self termination.        **
**                                      (range : 0 ~ OS_APPLICATION_COUNT - 1)**
**                        RestartOption Either RESTART for doing a restart of **
**                                      the OS-Application or NO_RESTART if   **
**                                      OS-Application shall not be restarted.**
**                                      (range : RESTART, NO_RESTART)         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                        - E_OK : No error                                   **
**                        - OS_E_OK_AND_LOAD : Rescheduling is needed         **
**                        - OS_E_OK_AND_SCHEDULE : RestartTask activated and  **
**                                                 scheduling is needed       **
**                        - E_OS_LIMIT : RestartTask already activated        **
**                                                                            **
** Preconditions        : StartOS() function should be called,                **
**                        <Application> should be checked                     **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask, Os_GaaApplication, Os_GpLinkTask   **
**                        Os_GaaStaticTask, Os_GaaStaticApplication           **
**                        Os_GaaTask, Os_GddAppId, Os_GusCallevelCheck,       **
**                        Os_GulOsAppSP, Os_GulOsAppSPBtm                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReleaseResourceService(),                        **
**                        ReleaseSpinlock(),                                  **
**                        Os_KillTask(),                                      **
**                        Os_TaskKillHook(),                                  **
**                        Os_KillIsr(),                                       **
**                        Os_IsrKillHook(),                                   **
**                        Os_DisableAppInterrupts(),                          **
**                        Os_RemoveAlarm(),                                   **
**                        Os_DoStopScheduleTable(),                           **
**                        ShutdownOS()                                        **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
/* polyspace +4 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified"*/
/* polyspace +3 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +2 CODE-METRICS:PATH [Not a defect:Low] "The display of specific values of the number of paths is justified" */
/* polyspace +1 MISRA-C3:17.2 [Justified:Low] "Os_ActivateTaskService-> Os_StartTimeFrame #if (OS_TASK_TP_TF == STD_ON) -> Os_ProtectionHookService -> Os_DoTerminateApplication -> #if (OS_RESTART_TASK == STD_ON) Os_ActivateTaskService" */
FUNC(StatusType, OS_CODE) Os_DoTerminateApplication(
                         ApplicationType Application, RestartType RestartOption)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  #if ((OS_ALARM == STD_ON)||(OS_SCHEDTABLE == STD_ON)||\
                                                    (OS_RESTART_TASK == STD_ON))
  P2CONST(Tdd_Os_Application, AUTOMATIC, OS_CONST) LpStaticApplication;
  #endif
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpLinkTask;
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpPreviousLinkTask;
  #if (OS_ALARM == STD_ON)
  P2VAR(Tdd_Os_Alarm, AUTOMATIC, OS_VAR) LpApplAlarm;
  #endif
  #if (OS_SCHEDTABLE == STD_ON)
  P2VAR(Tdd_Os_SchedTable, AUTOMATIC, OS_VAR) LpSchedTable;
  #endif
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  #if (OS_SCHEDTABLE == STD_ON)
  ScheduleTableType LddSchedTbleCount;
  #endif
  #if (OS_ALARM == STD_ON)
  AlarmType LddAlarmCount;
  #endif
  StatusType LenStatusReturn;
  #if (OS_TASK == STD_ON)
  TaskType LddTaskCount;
  LddTaskCount = Os_Task_Count;
  #endif
  LenStatusReturn = E_OK;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +2 MISRA-C3:D4.14 [Justified:Low] "Application have been checked by macro OS_CHECK_APPL_ID_ERROR before using" */
  /* Update the status as TERMINATING(internal status) */
  Os_GaaApplication[Application].ddState = APPLICATION_TERMINATING;

  #if ((OS_ALARM == STD_ON)||(OS_SCHEDTABLE == STD_ON)||\
                                                    (OS_RESTART_TASK == STD_ON))
  LpStaticApplication = &Os_GaaStaticApplication[Application];
  #endif
  LpLinkTask = Os_GpLinkTask[OS_CORE_ID];

  LpPreviousLinkTask = NULL_PTR;

  do
  {
    LpStaticTask = &Os_GaaStaticTask[LpLinkTask->ddTaskID];
    /* Check if the Task's APP ID matches the requested App ID */
    if (Application == LpStaticTask->ddAppId)
    {
      #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
      if (LpStaticTask->usType != OS_ISR2)
      #endif
      {
        #if (OS_RESOURCE == STD_ON)
        /* Release all the acquired resources */
        Os_ReleaseResourceService(LpStaticTask);
        #endif

        #if (OS_SPINLOCK == STD_ON)
        if ((LpStaticTask->pTask->ddSpinlock) != OS_ZERO)
        {
          do
          {
            (void)ReleaseSpinlock(Os_GaaTask
                [Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock);
          } while (Os_GaaTask
              [Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock != OS_ZERO);
        }
        #endif /* End of if (OS_SPINLOCK == STD_ON) */

        /* Kill the Task */
        Os_KillTask(LpStaticTask);
        #if (OS_PROFILING_HOOK == STD_ON)
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        Os_TaskKillHook(OS_CORE_ID, LpStaticTask->ddTaskId);
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        #endif

        #if (OS_USE_ARTI == STD_ON)
        if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
        {
          /* All TASK state in the specified application changes from READY to SUSPENDED bucause Application is termated */          
          /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
          ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Terminate, LpStaticTask->ddTaskId);
          /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        }
        #endif /* End of if (OS_USE_ARTI == STD_ON) */
      }
      #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
      else
      {
        /* Kill the ISR */
        Os_KillIsr(LpStaticTask);
        #if (OS_PROFILING_HOOK == STD_ON)
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        Os_IsrKillHook(OS_CORE_ID, LpStaticTask->ddTaskId);
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        #endif
        #if (OS_USE_ARTI == STD_ON)
        if(LpStaticTask->usType == OS_ISR2)
        {
           /* All ISR state in the specified application changes from RDADY to SUSPENDED bucause Application is termated */
          /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
           ARTI_TRACE (NOSUSP, AR_CP_OSARTI_CAT2ISR, Os, OS_CORE_ID, OsCat2Isr_Stop, LpStaticTask->ddTaskId);
          /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        }
        #endif /* End of if (OS_USE_ARTI == STD_ON) */
      }
      #endif

      /* update the link list */
      if (LpPreviousLinkTask != NULL_PTR)
      {
        LpPreviousLinkTask->pLinkList = LpLinkTask->pLinkList;
      }
    } /* End of if (Application == LpStaticTask->ddAppId) */
    else
    {
      if ((Os_GpLinkTask[OS_CORE_ID] != LpLinkTask) && (LpPreviousLinkTask == NULL_PTR))
      {
        Os_GpLinkTask[OS_CORE_ID] = LpLinkTask;
        /* Rescheduling is needed */
        LenStatusReturn = OS_E_OK_AND_LOAD;
      }
      LpPreviousLinkTask = LpLinkTask;
    }
    LpLinkTask = LpLinkTask->pLinkList;
  } while (LpLinkTask != NULL_PTR);

  #if (OS_TASK_COUNT > OS_PRE_ZERO)
  /* Check if a task is NOT in SUSPENDED state */
  while (LddTaskCount != OS_ZERO)
  {
    LpStaticTask = &Os_GaaStaticTask[LddTaskCount];
    if (LpStaticTask->ddAppId == Application)
    {
      #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
      if (LpStaticTask->usType != OS_ISR2)
      #endif
      {
        if (LpStaticTask->pTask->ddState == WAITING)
        {
          /* Kill the Task */
          Os_KillTask(LpStaticTask);
          #if (OS_PROFILING_HOOK == STD_ON)
          /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
          Os_TaskKillHook(OS_CORE_ID, LpStaticTask->ddTaskId);
          /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          #endif

          #if (OS_USE_ARTI == STD_ON)
          if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
          {
            /* All TASK state in the specified application changes from WAITING to SUSPENDED bucause Application is termated */
            /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
            /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
            ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Terminate, LpStaticTask->ddTaskId);
            /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
            /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          }
          #endif /* End of if (OS_USE_ARTI == STD_ON) */
        }
      }
    }
    LddTaskCount--;
  }
  #endif

  #if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
  /* Disable ISR belonging to this application */
  Os_DisableAppInterrupts(Application);
  #endif
  #if (OS_ALARM == STD_ON)
  /* Count Alarms belonging to same application */
  LddAlarmCount = LpStaticApplication->ddNoOfAlarm;
  /* Point to the corresponding alarm of the application */
  LpApplAlarm = LpStaticApplication->pApplicationAlarm;
  /* Run through the while loop for all the alarms */
  while (LddAlarmCount != OS_ZERO)
  {
    /* Check if Alarm is in running state */
    if (LpApplAlarm->ucAlarmState != OS_ALARM_SLEEP)
    {
      /* Remove alarm from the queue */
      Os_RemoveAlarm(LpApplAlarm);
      /* Change State alarm to SLEEP */
      LpApplAlarm->ucAlarmState = OS_ALARM_SLEEP;
    } /* End of if (LpApplAlarm->ucAlarmState != OS_ALARM_SLEEP) */
    /* Point to next Alarm */
    /* polyspace +1 MISRA-C3:18.4 [Justified:Low] "Increment operator on pointer used to achieve better throughput" */
    LpApplAlarm++;

    /* Decrement alarm count */
    LddAlarmCount--;
  }
  #endif /* End of if (OS_ALARM == STD_ON) */
  #if (OS_SCHEDTABLE == STD_ON)
  /* Count Schedule Tables belonging to same application */
  LddSchedTbleCount = LpStaticApplication->ddNoOfStaticSchedTable;
  /* Get the pointer to corresponding schedule table */
  LpSchedTable = LpStaticApplication->pApplicationScheTbl;
  /* Run through the while loop for all the Schedule Table */
  while (LddSchedTbleCount != OS_ZERO)
  {
    /* Invoke Os_DoStopScheduleTable */
    (void)Os_DoStopScheduleTable(LpSchedTable->ddSchedTableId, OS_FALSE);
    /* Point to next Schedule Table */
    LpSchedTable++;
    /* Decrement alarm count */
    LddSchedTbleCount--;
  }
  #endif /* End of if (OS_SCHEDTABLE == STD_ON) */
  /* Initialize OS Applicaiton Stack */
  Os_GulOsAppSP[Application] = Os_GulOsAppSPBtm[Application];
  /* polyspace +2 CERT-C:INT36-C CWE:704 [Justified:Low] "This conversion cannot be modified to handle memory" */
  /* polyspace +1 MISRA-C3:11.4 [Justified:Medium] "Conversion is needed for implementation" */
  *((Os_StackType*)(Os_GulOsAppSPTop[Application])) = OS_STACK_PATTERN;

  #if (OS_RESTART_TASK == STD_ON)

  /* Check if Restart Option is Restart */
  if (RestartOption == RESTART)
  {
    if (LpStaticApplication->pRestartTask != NULL_PTR)
    {
      /* Invoke Os_ActivatetaskService() to put the task in READY task list */
      LenStatusReturn |= Os_ActivateTaskService
                                            (LpStaticApplication->pRestartTask);
      /* Change state of Application to Restarting */
      Os_GaaApplication[Application].ddState = APPLICATION_RESTARTING;
    } /* End of if (LpStaticApplication->pRestartTask != NULL_PTR) */
    else
    {
      /* Invoke Shutdown as RestartTask is not configured */
      ShutdownOS(E_OS_SYS_PANIC); /* FIXME: OS244, OS557 review dglee */
    }
  } /* End of if (RestartOption == RESTART) */
  #else /* End of if (OS_RESTART_TASK == STD_ON) */
  /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "This is used to explicit the non-using variable" */
  OS_UNUSED(RestartOption);

  #endif /* End of if (OS_RESTART_TASK == STD_ON) */
  #if(OS_ERROR_HOOK == STD_ON)
  /*
   * In case of Self termination from an Error hook, ErrorHook variable should
   * be reset in order to avoid call level errors in further API call
   */
  if ((Os_GddAppId[OS_CORE_ID] == Application) &&
      ((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_ERRORHOOK)
                                                            != (uint16)OS_ZERO))
  {
    Os_GusCallevelCheck[OS_CORE_ID] &= (uint16)((uint16)0xFFFF & ~(uint16)OS_CONTEXT_ERRORHOOK);
  }
  #endif

  if (Os_GaaApplication[Application].ddState != APPLICATION_RESTARTING)
  {  /* Update the status as TERMINATED */
    Os_GaaApplication[Application].ddState = APPLICATION_TERMINATED;
  }

  return (LenStatusReturn);
} /* End of Os_TerminateApplService(ApplicationType Application, RestartType
   *RestartOption) */

#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernTerminateApplication                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Service Terminates the specified application   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Application   The identifier of the OS-Application  **
**                                      to be terminated. If the caller       **
**                                      belongs to <Application> the call     **
**                                      results in a self termination.        **
**                                      (range : 0 ~ OS_APPLICATION_COUNT - 1)**
**                        RestartOption Either RESTART for doing a restart of **
**                                      the OS-Application or NO_RESTART if   **
**                                      OS-Application shall not be restarted.**
**                                      (range : RESTART, NO_RESTART)         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                        - E_OK : No error                                   **
**                        - E_OS_DISABLEDINT : Interrupts are disabled by user**
**                        - E_OS_CALLEVEL : It is called from wrong context   **
**                        - E_OS_ID : <Application> was not valid             **
**                        - E_OS_VALUE : <RestartOption> was not valid        **
**                        - E_OS_STATE : The state of <Application> does not  **
**                                       allow terminating <Application>      **
**                        - E_OS_LIMIT : RestartTask already activated        **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_DoTerminateApplication(),                        **
**                        Os_SendTerminateApplication(),                      **
**                        Os_TaskPreemptionHook(),                            **
**                        Os_ScheduleService()                                **
*******************************************************************************/
#if (OS_SCALABILITY_CLASS >= OS_SC3)
/* polyspace +3 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified" */
/* polyspace +2 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +1 CODE-METRICS:PATH [Not a defect:Low] "The display of specific values of the number of paths is justified" */
FUNC(StatusType, OS_CODE) Os_KernTerminateApplication(
                         ApplicationType Application, RestartType RestartOption)
{
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Set Return status to E_OK */
  LenStatusReturn = E_OK;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check whether interrupts are not disabled by user */

  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(TERMINATEAPPLICATION, LenStatusReturn);
  /* Check whether the call is for self termination from error hook*/
  OS_SELF_TERMINATION_CHECK(LenStatusReturn, Application);
  /* Check whether Application is greater than number of Application count */
  OS_CHECK_APPL_ID_ERROR(Application, LenStatusReturn);
  /* Check if Restart option is valid or not */
  OS_CHECK_RESTART_VALUE_ERROR(LenStatusReturn, RestartOption);
  /* Check if caller belongs to non trusted application */
  OS_CHECK_CALLER_APPLICATION_ERROR(Application, LenStatusReturn);
  /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] "Application index is checked by macro OS_CHECK_APPL_ID_ERROR before using." */

  /* Check if appllication is in TERMINATED state */
  OS_CHECK_APPL_TERMINATED_STATE_ERROR(Application, LenStatusReturn);
  /* Check if Caller has access to terminate the application */
  OS_CHECK_APPL_CALLER_ACCESS_ERROR(Application, LenStatusReturn);
  /* Check if appllication is in Restarted state */
  OS_CHECK_APPL_RESTART_STATE_ERROR(Application, LenStatusReturn, RestartOption);


  if ((LenStatusReturn == E_OK) &&
      ((Os_GaaApplication[Application].ddState) != APPLICATION_TERMINATING))
  {
    #if (OS_MULTICORE == STD_ON)
    /* Check if new task belongs to same core */
    if (Os_GaaStaticApplication[Application].ddCoreID != OS_CORE_ID)
    {
      /* polyspace-end MISRA-C3:D4.14 [Justified:Low] "Application index is checked by macro OS_CHECK_APPL_ID_ERROR before using." */
      /* Call Os_SendActivateTask to schedule task on respective core */
      LenStatusReturn = Os_SendTerminateApplication(Application, RestartOption);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Invoke Os_TerminateApplService function */
      LenStatusReturn = Os_DoTerminateApplication(Application, RestartOption);
    }

    if (LenStatusReturn >= OS_E_OK_AND_LOAD)
    {
      /* Load context */
      OS_RELOADCONTEXT();
    }
    #if (OS_RESTART_TASK == STD_ON)
    else if (LenStatusReturn == OS_E_OK_AND_SCHEDULE)
    {
      Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = READY;
      #if (OS_PROFILING_HOOK == STD_ON)
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      Os_TaskPreemptionHook(OS_CORE_ID, Os_GpStaticTask[OS_CORE_ID]->ddTaskId);
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      #endif

      #if (OS_USE_ARTI == STD_ON)
      /* This condition has no effect because the LenStatusReturn variable can never be OS_E_OK_AND_SCHEDULE. */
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
      /* NOTE: Os_RunTask() separately executed later. */
      Os_ScheduleService();
      /* Save and load context */
      OS_SAVECONTEXT();
    }
    #endif
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
    {
      /* do nothing */
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    /* Mask the Status Return value */
    LenStatusReturn &= OS_STATUS_MASK;

  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store service ID of TerminateApplication */
    OS_STORE_SERVICE(OSServiceId_TerminateApplication);
    /* Store the parameter 1 - Application */
    OS_STORE_PARAM1_APPLICATION(Application);
    /* Store the parameter 2 - RestartOption */
    OS_STORE_PARAM2_RESTARTOPTION(RestartOption);
    /* Call Error Hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif /* End of if (OS_STATUS == EXTENDED) */
  /* Return the value */

  return (LenStatusReturn);
} /* End of TerminateApplication(ApplicationType Application, RestartType
   *RestartOption) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KernCallTrustedFunction                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service shall switch the processor into        **
**                        privileged mode AND shall call the function         **
**                        <FunctionIndex> out of a list of implementation     **
**                        specific trusted functions                          **
**                                                                            **
** Sync/Async           : Depends on called function. If called function is   **
**                        synchronous then service is synchronous.            **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : FunctionIndex  Index of the function to be called   **
**                                       (range : 0 ~ OS_TRUSTED_FUNC_COUNT   **
**                                        - 1)                                **
**                        FunctionParams Pointer to the parameters for the    **
**                                       function - specified by the          **
**                                       FunctionIndex - to be called.        **
**                                       If no parameters are provided, a     **
**                                       NULL pointer has to be passed.       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                        - E_OK : No error                                   **
**                        - E_OS_DISABLEDINT : Interrupts are disabled by user**
**                        - E_OS_CALLEVEL : It is called from wrong context   **
**                        - E_OS_SERVICEID : No function defined for this     **
**                                           index                            **
**                        - E_OS_ACCESS : The Target trusted function is part **
**                                        of an OS-Application on another core**
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GddAppId, Os_GaaTrustedFunction                  **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_DisableAppInterrupts(),                          **
**                        Os_ForceTimingCore(),                               **
**                        Os_EnableAppInterrupts()                            **
*******************************************************************************/
/* polyspace +3 MISRA-C3:8.13 [Justified:Low] "This pointer is modified by syscall but not visible in polyspace" */
#if (OS_TRUSTED_FUNC_COUNT != OS_PRE_ZERO)
FUNC(StatusType, OS_CODE) Os_KernCallTrustedFunction( TrustedFunctionIndexType
                  FunctionIndex, TrustedFunctionParameterRefType FunctionParams)
{
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if (OS_APPLICATION == STD_ON)
  ApplicationType PrevAppId;
  #endif

  LenStatusReturn = E_OK;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CALLTRUSTEDFUNCTION, LenStatusReturn);
  /* Check the index of trusted function */
  OS_CHECK_TRUSTED_FUNCTION_INDEX(FunctionIndex, LenStatusReturn);
  #if ((OS_MULTICORE == STD_ON) && (OS_STATUS == EXTENDED))
  /* Check trusted function is part of an OS-Application on another core */
  OS_CHECK_TRUSTED_FUNCTION_CORE(FunctionIndex, LenStatusReturn);
  #endif

  if (LenStatusReturn == E_OK)
  {
    if(Os_GucTrustedFuncCount[OS_CORE_ID] == OS_ZERO)
    {
	  #if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
      Os_DisableAppInterrupts(Os_GddAppId[OS_CORE_ID]);
	  #endif
      Os_GaaApplication[Os_GddAppId[OS_CORE_ID]].ddState |= \
                                                APPLICATION_HAS_CALLTRUSTEDFUNC;
    }

    Os_GucTrustedFuncCount[OS_CORE_ID]++;
    #if (OS_APPLICATION == STD_ON)
    /* Update current application identifier in case of trusted function */
    Os_GddCurAppId[OS_CORE_ID] =
                              Os_GaaTrustedFunction[FunctionIndex].ddOwnerAppId;
    /* Store the application id to restore */
    PrevAppId = Os_GddCurAppId[OS_CORE_ID];
    #endif
    /* Invoking the trusted function based on the functionindex  */
    Os_GaaTrustedFunction[FunctionIndex].pTrustedFunc(FunctionIndex, FunctionParams);
    #if (OS_APPLICATION == STD_ON)
    /* Restore the previous application id after exiting the call trusted function  */
    Os_GddCurAppId[OS_CORE_ID] = PrevAppId;
    #endif
    Os_GucTrustedFuncCount[OS_CORE_ID]--;
    #if (OS_TIMING_PROTECTION == STD_ON)
    if(((Os_GucTrustedFuncCount[OS_CORE_ID] == OS_ZERO) &&
                         (Os_GblTimeViolationDelayed[OS_CORE_ID] == OS_TRUE)) ||
        (((Os_GaaStaticApplication[Os_GddCurAppId[OS_CORE_ID]].blHasDelay)
            == OS_FALSE) && (Os_GblTimeViolationDelayed[OS_CORE_ID] == OS_TRUE)))
    {
      Os_ForceTimingCore(OS_CORE_ID);
    }
    #endif

    if(Os_GucTrustedFuncCount[OS_CORE_ID] == OS_ZERO)
    {
      #if((OS_CAT2_ISR_COUNT != OS_ZERO) && (OS_APPLICATION == STD_ON))
      Os_EnableAppInterrupts();
      #endif
      /* polyspace +1 MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
      Os_GaaApplication[Os_GddAppId[OS_CORE_ID]].ddState &= \
                                               ~APPLICATION_HAS_CALLTRUSTEDFUNC;
    }
  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)
  else
  {
    /* Store the service ID of CallTrustedFunction */
    OS_STORE_SERVICE(OSServiceId_CallTrustedFunction);

    /* Store the parameter 1 - FunctionIndex */
    OS_STORE_PARAM1_FUNCTIONINDEX(FunctionIndex);

    /* Call Error Hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif
  return (LenStatusReturn);
} /* End of CallTrustedFunction(TrustedFunctionIndexType FunctionIndex,
   *TrustedFunctionParameterRefType FunctionParams) */
#endif /* End of if (OS_SCALABILITY_CLASS >= OS_SC3) */

/*******************************************************************************
** Function Name        : Os_KillTaskOrISR                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to terminate Task/ISR forcibly **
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
** Return parameter     : StatusType                                          **
**                        - E_OK : No error                                   **
**                        - OS_E_OK_AND_LOAD : Rescheduling is needed         **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s) :                                **
**                        Os_GpLinkTask, Os_GaaTask, Os_GaaStaticTask         **
**                        Os_GddFaultyTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_KillTask(), Os_KillIsr(),                        **
**                        Os_ReleaseResourceService(), ReleaseSpinlock()      **
*******************************************************************************/
#if (OS_PROTECTION_HOOK == STD_ON)
/* polyspace +2 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +1 MISRA-C3:17.2 [Justified:Low] "ReleaseSpinlock -> OS_SYSCALL_RELEASESPINLOCK -> Os_SystemCallReleaseSpinlock ->Os_KernReleaseSpinlock ->Os_SpinlockUnLockMethod -> Os_SpinlockUnLockResource -> Os_ScheduleService -> Os_CheckStack -> Os_ProtectionHookService -> Os_KillTaskOrISR" */
FUNC(StatusType, OS_CODE) Os_KillTaskOrISR(void)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  #if (OS_TIMING_PROTECTION == STD_ON)
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpLinkTask;
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpPreviousLinkTask;
  #endif
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;
  TaskType LddFaultyTaskId;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if (OS_TIMING_PROTECTION == STD_ON)
  /* polyspace +3 MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace +2 CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace +1 CWE:119,125,131 DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  if (Os_GddFaultyTask[OS_CORE_ID] != INVALID_TASK)
  {
    LddFaultyTaskId = Os_GddFaultyTask[OS_CORE_ID];
  }
  else
  #endif
  {
    LddFaultyTaskId = Os_GpLinkTask[OS_CORE_ID]->ddTaskID;
  }

  #if (OS_TIMING_PROTECTION == STD_ON)
  LenStatusReturn = E_OK;
  #endif
  LpStaticTask = &Os_GaaStaticTask[LddFaultyTaskId];
  #if (OS_RESOURCE == STD_ON)
  Os_ReleaseResourceService(LpStaticTask);
  #endif
  #if (OS_SPINLOCK == STD_ON)
  if ((Os_GaaTask[LddFaultyTaskId].ddSpinlock) != OS_ZERO)
  {
    do
    {
      (void)ReleaseSpinlock(Os_GaaTask[LddFaultyTaskId].ddSpinlock);
    } while (
      Os_GaaTask[LddFaultyTaskId].ddSpinlock != OS_ZERO);
  } /* End of if ((Os_GaaTask[LddFaultyTaskId].ddSpinlock)
     *!= OS_ZERO) */
  #endif /* End of if (OS_SPINLOCK == STD_ON) */

  /* If object to be killed is a Task */
  #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
  if (LpStaticTask->usType != OS_ISR2)
  #endif
  {
    /* Kill the Task */
    Os_KillTask(LpStaticTask);

    /* Invoke ProfilingHook if it is enable */
    #if (OS_PROFILING_HOOK == STD_ON)
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */    
    Os_TaskKillHook(OS_CORE_ID, LpStaticTask->ddTaskId);
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
    #endif

    #if (OS_USE_ARTI == STD_ON)
	  if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
    {
      /* The TASK state changes from ANY to SUSPENDED bucause the Task is killed */
      /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
      /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
      ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Terminate, LpStaticTask->ddTaskId);
      /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
      /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
	  }
    #endif /* End of if (OS_USE_ARTI == STD_ON) */
  } /* End of if (LpStaticTask->ucType != OS_ISR2) */
  #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
  else
  {
    Os_KillIsr(LpStaticTask);

    /* Invoke ProfilingHook if it is enable */
    #if (OS_PROFILING_HOOK == STD_ON)
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
    Os_IsrKillHook(OS_CORE_ID, LpStaticTask->ddTaskId);
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
    #endif
    
    #if (OS_USE_ARTI == STD_ON)
	  if(LpStaticTask->usType == OS_ISR2)
    {
      /* The ISR state changes from SUSPENDED to ANY bucause the Isr is killed */
      /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
      /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
      ARTI_TRACE (NOSUSP, AR_CP_OSARTI_CAT2ISR, Os, OS_CORE_ID, OsCat2Isr_Stop, LpStaticTask->ddTaskId);
      /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
      /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
	  }
    #endif /* End of if (OS_USE_ARTI == STD_ON) */
  } /* End of else */
  #endif

  #if (OS_TIMING_PROTECTION == STD_ON)
  LpLinkTask = Os_GpLinkTask[OS_CORE_ID];
  LpPreviousLinkTask = NULL_PTR;

  /* Find killed Task/Isr and update LinkList */
  while (LpLinkTask != NULL_PTR)
  {
    if (LpLinkTask->ddTaskID == LddFaultyTaskId)
    {
      if (LpPreviousLinkTask == NULL_PTR)
      {
        /* Update Os_GpLinkTask with next task */
        Os_GpLinkTask[OS_CORE_ID] = LpLinkTask->pLinkList;
        LenStatusReturn = OS_E_OK_AND_LOAD;
      }
      else
      {
        /* Remove killed task in LinkList */
        LpPreviousLinkTask->pLinkList = LpLinkTask->pLinkList;
      }
      break;
    }
    else
    {
      LpPreviousLinkTask = LpLinkTask;
    }
    LpLinkTask = LpLinkTask->pLinkList;
  }
  #else
  /* Update Os_GpLinkTask with next task */
  Os_GpLinkTask[OS_CORE_ID] = Os_GpLinkTask[OS_CORE_ID]->pLinkList;
  LenStatusReturn = OS_E_OK_AND_LOAD;
  #endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */

  return (LenStatusReturn);
} /* End of Os_KillTaskOrISR(void) */
#endif /* End of if (OS_PROTECTION_HOOK == STD_ON) */
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#define OS_API_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
#if (OS_MEMORY_PROTECTION == STD_ON)
/*******************************************************************************
** Function Name        : Os_CallCheckTaskMemoryAccess                        **
**                                                                            **
** Service ID           : OSServiceId_CheckTaskMemoryAccess                   **
**                                                                            **
** Description          : This service checks if a memory region is write/    **
**                        read/execute accessible and also returns information**
**                        if the memory region is part of the stack space.    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID   Task reference                             **
**                                 (range : 0 ~ OS_TASK_COUNT                 **
**                                              + OS_CORE_COUNT - 1)          **
**                        Address  Start of memory area                       **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                        Size     Size of memory area                        **
**                                 (range : 0u ~ 0xFFFFFFFFu)                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : AccessType                                          **
**                        - OS_READ_ONLY                                      **
**                        - OS_READ_WRITE                                     **
**                        - OS_EXECUTE                                        **
**                        - NO_ACCESS : Interrupts are disabled by user or    **
**                                      It is called from wrong context or    **
**                                      <TaskID> is not valid                 **
**                                                                            **
** Preconditions        : StartOS() API should be invoked                     **
**                                                                            **
** Remarks              : Global Variable(s)  : None                          **
**                        Function(s) invoked : None                          **
*******************************************************************************/
/* polyspace +2 MISRA-C3:8.13 [Justified:Low] "This pointer is modified by syscall but not visible in polyspace*/
FUNC(AccessType, OS_CODE) Os_CallCheckTaskMemoryAccess
    (TaskType TaskID, MemoryStartAddressType Address, MemorySizeType Size)
{
  AccessType LddAccessReturn = NO_ACCESS;
  LddAccessReturn = OS_SYSCALL_CHECKTASKMEMORYACCESS(TaskID, Address, Size);

  return LddAccessReturn;
}
#endif
#define OS_API_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-end MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/


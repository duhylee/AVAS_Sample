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
**  SRC-MODULE: Os_Shutdown.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of  Shutdown functionality.                         **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]:                                              **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025   JH.Lee           Jira CP44STD-5505                 **
** 2.0.0     07-Mar-2025   HJKim            Jira CP44-12057                   **
** 1.5.0     26-Apr-2023   SH.Yoo           Jira CP44-2028                    **
** 1.5.0     26-Apr-2023   SH.Yoo           Jira CP44-2005                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.0.5     16-Sep-2020   Thao             R44-Redmine #13398 Change access  **
**                                          rights of specific Os application **
**                                          Hooks                             **
** 1.0.4     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
** 1.0.3     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Add comment for Misra-C D4.9      **
** 1.0.2     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Fixed Misra-C 20.7                **
** 1.0.1     14-Aug-2020   Thao             R44-Redmine #13463                **
**                                          Add SRS Traceability              **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os RAM header file */
#include "Os_Shutdown.h"          /* Os Shutdown header file */
#include "Os_Error.h"             /* Os Error header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_SpinLock.h"          /* Os Spinlock header file */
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
** Function Name        : Os_ShutdownCore                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to shutdown specific core   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : Error, ShutdownType                                 **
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
**                        Os_GaaCore, Os_GaaStaticAppHook,                    **
**                        Os_Application_Count, Os_GblCoreShutdown            **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetSyncCountShutDown(),                          **
**                        Os_WaitSyncShutDown()                               **
*******************************************************************************/
/* NOTE: Shutdown synchronized before global ShutdownHook and others */
FUNC(void, OS_CODE) Os_ShutdownCore(StatusType Error,
                                                   Os_ShutdownType ShutdownType)
{
  #if (OS_APP_SHUTDOWN_HOOK == STD_ON)
  P2CONST(Tdd_Os_ApplicationHook, AUTOMATIC, OS_CONST) LpApplication;
  uint8 LucAppCount;
  #endif
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if (OS_APP_SHUTDOWN_HOOK == STD_ON)
  /* Point to first application */
  LpApplication = &Os_GaaStaticAppHook[OS_ZERO];
  LucAppCount = OS_ZERO;

  /* Run through the while loop for all the applications */
  do
  {
    /* Check if AppShutdownHook is configured for the application */
    if (LpApplication->pShutDownHook != NULL_PTR)
    {
      #if(OS_MULTICORE == STD_ON)
      if (Os_GaaStaticAppHook[LucAppCount].ddCoreID == OS_CORE_ID)
      #endif
      {
        /* Process Application ShutdownHook */
        OS_PROCESS_APP_SHUTDOWNHOOK((ApplicationType)LucAppCount, (LpApplication->pShutDownHook), Error);
      }
    }
    /* Point to next application */
    LucAppCount++;
    LpApplication++;
  } while (LucAppCount < Os_Application_Count);
  #else
  OS_UNUSED(Error);
  #endif /* End of if (OS_APP_SHUTDOWN_HOOK == STD_ON) */

  #if (OS_MULTICORE == STD_ON)
  /* Set a flag for core shutdown */
  /* polyspace +3 MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
  /* polyspace +2 MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
  Os_GblCoreShutdown[OS_CORE_ID] = OS_TRUE;

  Os_SetSyncCountShutDown();
  if (ShutdownType == OS_SHUTDOWN_SYNCHRONIZED)
  {
    /* Wait for Synchronization till all the cores shut down */
    Os_WaitSyncShutDown();
  }
  #else
  OS_UNUSED(ShutdownType);
  #endif

  #if (OS_SHUTDOWN_HOOK == STD_ON)
  /* Process ShutdownHook */
  OS_PROCESS_SHUTDOWNHOOK(Error);
  #endif
  /* Disable all interrupts */
  OS_DISABLEINTERRUPTS();

  /* when using debugger, the "halt" mode can be exited,
   *   so this infinite loop is used only in this case */
  OS_INFINITELOOP();

} /* End of Os_ShutdownCore(StatusType Error) */

/*******************************************************************************
** Function Name        : Os_KernShutdownOS                                   **
**                                                                            **
** Service ID           : OSServiceId_ShutdownOS                              **
**                                                                            **
** Description          : This function is called when OS needs to be         **
**                        shutdown                                            **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Error                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :   N/A                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ShutdownOSService()                              **
*******************************************************************************/
/* NOTE: [OS617] ShutdownOS shall shutdown the core on which it was called. */
FUNC(void, OS_CODE) Os_KernShutdownOS(StatusType Error)
{
  StatusType LenStatusReturn;
  #if((OS_SCALABILITY_CLASS > OS_SC2) && (OS_TRUSTED_START_INDX != OS_ZERO))
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  #endif
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(SHUTDOWNOS, LenStatusReturn);
  /* polyspace +4 MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
  /* polyspace +3 MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
  /* Check if the caller belongs to a non-trusted application: OS054*/
  OS_CHECK_CALLER_APPLICATION_ERROR(OS_INVALID_VALUE, LenStatusReturn);

  if(LenStatusReturn == E_OK)
  {
    Os_ShutdownOSService(Error);
  }
} /* End of ShutdownOS(StatusType Error) */

/*******************************************************************************
** Function Name        : Os_ShutdownOSService                                **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : This function is called when OS needs to be         **
**                        shutdown forcibly                                   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non re-entrant                                      **
**                                                                            **
** Input Parameters     : Error                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :   None                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ShutdownCore(), Os_ReleaseAllSpinlocks()         **
*******************************************************************************/
FUNC(void, OS_CODE) Os_ShutdownOSService(StatusType Error)
{
  #if (OS_SPINLOCK == STD_ON)
  /* Release all the spinlocks associated with the core */
  Os_ReleaseAllSpinlocks();
  #endif
  /* Call Os_ShutdownCore */
  Os_ShutdownCore(Error, OS_SHUTDOWN_INDIVIDUAL);
}

/*******************************************************************************
** Function Name        : Os_SyncShutdownOSService                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : This function is called when OS needs to do         **
**                        synchronized shutdown forcibly                      **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non re-entrant                                      **
**                                                                            **
** Input Parameters     : Error                                               **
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
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReleaseAllSpinlocks(),                           **
**                        Os_ShutdownCore(),                                  **
**                        Os_SendShutdownAllCores()                           **
*******************************************************************************/
FUNC(void, OS_CODE) Os_SyncShutdownOSService(StatusType Error)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  CoreIDType LddCoreCount;
  #endif
  /* Disable all interrupts */
  OS_DISABLEINTERRUPTS();

  #if (OS_SPINLOCK == STD_ON)
  /* Release all the spinlocks associated with the core */
  Os_ReleaseAllSpinlocks();
  #endif

  #if (OS_MULTICORE == STD_ON)
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Send shutdown message to all cores. No answer is expected. */
  LddCoreCount = Os_Core_Count;
  do
  {
    LddCoreCount--;
    if (OS_CORE_ID != LddCoreCount)
    {
      Os_SendShutdownAllCores(LddCoreCount, Error);
    }
  } while (LddCoreCount != OS_ZERO);
  /* Call Os_ShutdownCore */
  Os_ShutdownCore(Error, OS_SHUTDOWN_SYNCHRONIZED);
  #else
  Os_ShutdownCore(Error, OS_SHUTDOWN_INDIVIDUAL);
  #endif
}

/*******************************************************************************
** Function Name        : Os_KernShutdownAllCores                             **
**                                                                            **
** Service ID           : OSServiceId_ShutdownAllCores                        **
**                                                                            **
** Description          : This function is called when OS needs to be         **
**                        shutdown on all the cores                           **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : Error                                               **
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
**                        Os_GblShutdownFlag, Os_GucError, Os_GddAppId        **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReleaseAllSpinlocks(),                           **
**                        Os_SendShutdownAllCores(),                          **
**                        Os_ShutdownCore()                                   **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_KernShutdownAllCores(StatusType Error)
{
  CoreIDType OS_CORE_ID;
  CoreIDType LddCoreCount;
  StatusType LenStatusReturn;

  /* Init the LenStatusReturn to E_OK */
  LenStatusReturn = E_OK;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(SHUTDOWNALLCORES, LenStatusReturn);
  /* polyspace +3 MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
  /* polyspace +2 MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
  /* Check if caller belongs to non trusted application  OS716*/
  OS_CHECK_CALLER_APPLICATION_ERROR(OS_INVALID_VALUE, LenStatusReturn);

  if(LenStatusReturn == E_OK)
  {
    /* Disable all interrupts */
    OS_DISABLEINTERRUPTS();

    #if (OS_SPINLOCK == STD_ON)
    /* Release all the spinlocks associated with the core */
    Os_ReleaseAllSpinlocks();
    #endif
    /* Send shutdown message to all cores. No answer is expected. */
    LddCoreCount = Os_Core_Count;
    do
    {
      LddCoreCount--;
      if (OS_CORE_ID != LddCoreCount)
      {
        Os_SendShutdownAllCores(LddCoreCount, Error);
      }
    } while (LddCoreCount != OS_ZERO);

    /* Call Os_ShutdownCore */
    Os_ShutdownCore(Error, OS_SHUTDOWN_SYNCHRONIZED);
  }
} /* End of ShutdownAllCores(StatusType Error) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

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
**  SRC-MODULE: Os_Multicore.c                                                **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of Multicore functionality.                         **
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
** 2.0.0_HF2 13-Jun-2025   JH.Lee           Jira CP44STD-5505                 **
** 2.0.0     07-Mar-2025   HJKim            Jira CP44-12057                   **
** 1.5.1     06-Oct-2023   JC.Kim           Jira CP44-2438                    **
** 1.5.0     26-Apr-2023   SH.Yoo           Jira CP44-2028                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.0.2     07-Oct-2020   DanhDC1          R44-Redmine #15959                **
**                                          Remove un-used function           **
** 1.0.3     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
** 1.0.2     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Fixed Misra-C 17.2                **
** 1.0.1     14-Aug-2020   Thao             R44-Redmine #13463                **
**                                          Add SRS Traceability              **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os Ram header file */
#include "Os_Error.h"             /* Os Error header file */
#if (OS_MULTICORE == STD_ON)
#include "Os_MulticoreMessage.h"
#endif
/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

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
** Function Name        : Os_SetSyncFirst                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for first synchronization     **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GucSync1, Os_Core_Count                          **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetSpinlock(),                                   **
**                        Os_ReleaseSpinlock()                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_SetSyncFirst(void)
{
  /* Get Spinlock for the core */
  Os_GetSpinlock(OS_SPIN_LOCK_ZERO);
  /* Increment Synchronization variable */
  Os_GucSync1++;
  /* Release Spinlock */
  Os_ReleaseSpinlock(OS_SPIN_LOCK_ZERO);
  /* polyspace-begin CWE:1071 [Justified:Low] "Waiting section" */
  /* Wait in a while loop till all the cores are synchronized */
  do {
  } while (Os_GucSync1 < Os_Core_Count);
  /* polyspace-end CWE:1071 [Justified:Low] "Waiting section" */
} /* End of Os_SetSyncFirst(void) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_SetSyncSecond                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for second synchronization    **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GucSync1, Os_Core_Count                          **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetSpinlock(),                                   **
**                        Os_ReleaseSpinlock()                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_SetSyncSecond(void)
{
  /* Get Spinlock for the core */
  Os_GetSpinlock(OS_SPIN_LOCK_ZERO);
  /* Increment Synchronization variable */
  Os_GucSync1++;
  /* Release Spinlock */
  Os_ReleaseSpinlock(OS_SPIN_LOCK_ZERO);
  /*
   * Core is once synchronized during Os_SetSyncFirst().
   * This is the second sync
   */
  /* polyspace-begin CWE:1071 [Justified:Low] "Waiting section" */
  do {
  } while (Os_GucSync1 < (OS_SECOND_STEP * Os_Core_Count));
  /* polyspace-end CWE:1071 [Justified:Low] "Waiting section" */
} /* End of Os_SetSyncSecond(void) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_WaitSyncShutDown                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for shutdown synchronization  **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GucSync1, Os_Core_Count                          **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_WaitSyncShutDown(void)
{

  /*
   * Core is already synchronized twice (Os_SetSyncFirst/Os_SetSyncSecond).
   * This is the Third sync
   */
  /* polyspace-begin CWE:1071 [Justified:Low] "Waiting section" */
  do {
  } while (Os_GucSync1 < (OS_THIRD_STEP * Os_Core_Count));
  /* polyspace-end CWE:1071 [Justified:Low] "Waiting section" */
} /* End of Os_SetSyncShutDown(void) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_SetSyncCountShutDown                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for shutdown synchronization  **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GucSync1                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetSpinlock(),                                   **
**                        Os_ReleaseSpinlock()                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_SetSyncCountShutDown(void)
{
  /* Get Spinlock for the core */
  Os_GetSpinlock(OS_SPIN_LOCK_ZERO);

  /* Increment Synchronization variable */
  Os_GucSync1++;

  /* Release Spinlock */
  Os_ReleaseSpinlock(OS_SPIN_LOCK_ZERO);

} /* End of Os_SetSyncShutDown(void) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernGetCoreID                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for get core ID               **
**                                                                            **
** Sync/Async           : NA                                                  **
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
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(CoreIdType, OS_CODE) Os_KernGetCoreID(void)
{
  /* TODO Error Check for E_OS_DISABLEDINT is not done as per OS093 */
  return (CoreIdType)(Os_MyCore());
}
#endif
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#define OS_API_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Os_CallGetCoreID                                    **
**                                                                            **
** Service ID           : OS_ServiceID_GetCoreID                              **
**                                                                            **
** Description          : The function returns a unique core identifier.      **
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
** Return parameter     : CoreIdType                                          **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     : None                       **
**                        Function(s) invoked    : None                       **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(CoreIdType, OS_CODE) Os_CallGetCoreID(void)
{  
  CoreIdType LddCoreId = OS_CORE_ID_MASTER;
  LddCoreId = OS_SYSCALL_GETCOREID();

  return LddCoreId;
}
#endif /* OS_MULTICORE == STD_ON */
#define OS_API_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

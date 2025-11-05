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
**  SRC-MODULE: EcuM.c                                                        **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR EcuM Module                                           **
**                                                                            **
**  PURPOSE   : APIs implementation for EcuM module                           **
**                EcuM_GetVersionInfo                                         **
**                EcuM_Init                                                   **
**                EcuM_GoDownHaltPoll                                         **
**                EcuM_Shutdown                                               **
**                EcuM_SelectShutdownTarget                                   **
**                EcuM_GetShutdownTarget                                      **
**                EcuM_GetLastShutdownTarget                                  **
**                EcuM_SelectShutdownCause                                    **
**                EcuM_GetShutdownCause                                       **
**                EcuM_GetPendingWakeupEvents                                 **
**                EcuM_ClearWakeupEvent                                       **
**                EcuM_GetValidatedWakeupEvents                               **
**                EcuM_GetExpiredWakeupEvents                                 **
**                EcuM_SelectBootTarget                                       **
**                EcuM_GetBootTarget                                          **
**                EcuM_StartupTwo                                             **
**                EcuM_MainFunction                                           **
**                EcuM_SetRelWakeupAlarm                                      **
**                EcuM_SetAbsWakeupAlarm                                      **
**                EcuM_AbortWakeupAlarm                                       **
**                EcuM_GetCurrentTime                                         **
**                EcuM_GetWakeupTime                                          **
**                EcuM_SetClock                                               **
**                EcuM_GetResetReason                                         **
**                EcuM_RequestRUN                                             **
**                EcuM_ReleaseRUN                                             **
**                EcuM_RequestPOST_RUN                                        **
**                EcuM_ReleasePOST_RUN                                        **
**                EcuM_SetState                                               **
**                EcuM_SetWakeupEvent                                         **
**                EcuM_ValidateWakeupEvent                                    **
**                EcuM_SetRunState                                            **
**                EcuM_IsMasterCore                                           **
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
** 2.0.2     28-Mar-2025   Hongsuk Kim      CP44STD_801                       **
** 2.0.1     15-Jan-2025   Hongsuk Kim      CP44_15295                        **
** 2.0.0     31-Dec-2024   Hongsuk Kim      CP44_12046                        **
** 1.2.6     17-May-2024   Hongsuk Kim      CP44_3237 CP44_5396               **
** 1.2.0     04-Oct-2022   TriBD            R44_2021 #27878, #31620           **
** 1.1.6     10-Aug-2022   Manje Woo        CP44-727                          **
** 1.1.5     15-Mar-2021   TriBD            R44_2021 #24753                   **
** 1.1.1     21-Jun-2021   TriBD            R44_2021 #18655                   **
** 1.1.0     22-Mar-2021   TinhPV3          R44_2021 #17960                   **
** 1.0.1     05-Mar-2021   TinhPV3          R44_2021 #17961                   **
** 0.0.9     12-Dec-2020   TronDV           Fix polyspace and #17404          **
** 0.0.8     07-Dec-2020   TinhPV3          Multicores #17105, #17249         **
** 0.0.7     11-Nov-2020   TroNDV, HiepDK   Update traceability               **
** 0.0.6     30-Jul-2020   ThiNT8           R44-Redmine #655, #14588          **
** 0.0.5     15-Jul-2020   ThiNT8           R44-Redmine #655, #14603          **
** 0.0.4     29-May-2020   ThangMA          R44-Redmine #655, #13319          **
** 0.0.3     22-Apr-2020   LocLT5           R44-Redmine #655, #11893          **
** 0.0.2     07-Apr-2020   LocLT5           R44-Redmine #655, #8670           **
** 0.0.1     14-Feb-2020   ThangMA          R44-Redmine #655, #8668           **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "EcuM.h"
#include "EcuM_Ram.h"
#include "EcuM_Internal.h"
#include "Rte_EcuM.h"
#include "SchM_EcuM.h"
#include "BswM.h"
#include "BswM_EcuM.h"
#include "Rte_Main.h"
#include "ComM_EcuM.h"
#include "Os.h"

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
#include "Os_PortTypes.h"
#endif

#if (ECUM_ALARM_CLOCK_PRESENT == STD_ON)
#include "Gpt.h"
#include "EcuM_Os.h"
#endif

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define ECUM_START_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name        : EcuM_GetVersionInfo                                 **
**                                                                            **
** Service ID           : 0x00                                                **
**                                                                            **
** Description          : This Service returns the version information of ECU **
**                        State Manager Module.                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : versioninfo                                         **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
#if (STD_ON == ECUM_VERSION_INFO_API)
FUNC(void, ECUM_CODE) EcuM_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, ECUM_APPL_DATA) versioninfo)
{
  /* Check NULL pointer */
  if (versioninfo == NULL_PTR)
  /* polyspace +1 CWE:1071 [Justified:Low] "This part of code for NULL check" */
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETVERSIONINFO_SID, ECUM_E_PARAM_POINTER);
#endif
  }
  else
  {
    /* polyspace-begin MISRA-C3:D4.14 [Not a defect:Low] "VersionInfo will be checked before using" */
    /* polyspace-begin RTE:IDP [Not a defect:Low] "Pointer is checked manual and not NULL" */
    /* Load the vendor Id */
    versioninfo->vendorID         = ECUM_VENDOR_ID;

    /* Load the module Id */
    versioninfo->moduleID         = ECUM_MODULE_ID;

    /* Load Software Major Version */
    versioninfo->sw_major_version = ECUM_SW_MAJOR_VERSION;

    /* Load Software Minor Version */
    versioninfo->sw_minor_version = ECUM_SW_MINOR_VERSION;

    /* Load Software Patch Version */
    versioninfo->sw_patch_version = ECUM_SW_PATCH_VERSION;
    /* polyspace-end RTE:IDP [Not a defect:Low] "Pointer is checked manual and not NULL" */
    /* polyspace-end MISRA-C3:D4.14 */
  }
}
#endif /* (STD_ON == ECUM_VERSION_INFO_API) */

/*******************************************************************************
** Function Name        : EcuM_Init                                           **
**                                                                            **
** Service ID           : 0x01                                                **
**                                                                            **
** Description          : Initializes the ECU state manager and carries out   **
**                        the startup procedure. The function will never      **
**                        return (it calls StartOS)                           **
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
**                          EcuM_InitStatus, EcuM_ptrEcuMConfigPtr,           **
**                          EcuM_RunRequestStatus, EcuM_PostRunRequestStatus  **
**                          EcuM_ResetReason, EcuM_SleepModeId                **
**                          EcuM_LcfgHashValue, EcuM_AlarmTime                **
**                          EcuM_AlarmClock, EcuM_CoreID                      **
**                        Function(s) invoked    :                            **
**                          GetCoreID, EcuM_AL_SetProgrammableInterrupts,     **
**                          EcuM_AL_DriverInitZero, EcuM_PostInit,            **
**                          EcuM_DeterminePbConfiguration, EcuM_ErrorHook,    **
**                          EcuM_AL_DriverInitOne, StartOS, StartCore,        **
**                          EcuM_LoopDetection, EcuM_SelectShutdownTarget,    **
**                          Mcu_GetResetReason, EcuM_CheckResetReason,        **
**                          EcuM_AL_DriverInitCoreWise_PreOs                  **
*******************************************************************************/
/* polyspace +3 CODE-METRIC:path [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +2 CODE-METRIC:calls [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "This function should consider Multi-core environment" */
FUNC(void, ECUM_CODE) EcuM_Init(void)
{
  /* Local pointer for the Hash array EcuM_LcfgHashValue[] */
  P2CONST(uint32, ECUM_CONST, ECUM_CONST) ptrLcfgHashValue;

  uint32 i;
  uint8 sleepModeIndex;
  boolean result;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  CoreIdType coreId;
  StatusType status;

  /* FOR loop index variable */
  uint8 coreIdx;

  /* Set init value for status */
  status = E_NOT_OK;
#endif

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  uint8 alarmIndx;
#endif

  /* Variable for Hash array index */
  uint8 hashIndex;

  /* Set the variable EcuM_InitStatus to indicate EcuM is initialized */
  EcuM_InitStatus           = ECUM_INITIALIZED;

  /* Initialized global variable for Mode Handling */
  EcuM_RunRequestStatus     = (uint8)ECUM_RUNSTATUS_UNKNOWN;
  EcuM_PostRunRequestStatus = (uint8)ECUM_RUNSTATUS_UNKNOWN;

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  /* Get the core id of currently running core */
  coreId = GetCoreID();
  if (coreId == EcuM_CoreID[ECUM_ZERO])
#endif
  {
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
    for (alarmIndx = (uint8)ECUM_ZERO; alarmIndx < ECUM_NO_OF_ALARMS; alarmIndx++)
    {
      /* Initialize the run time AlarmTime array with configured value */
      EcuM_AlarmTime[alarmIndx] = EcuM_AlarmClock[alarmIndx].AlarmClockTimeOut;
    }

    /* Initialize EcuM clock value and the counter to increate EcuM clock */
    EcuM_RunningTimer      = (uint32)ECUM_ZERO;
    EcuM_RunCounterTime    = (uint32)ECUM_ZERO;
    EcuM_WakeupCounterTime = (uint32)ECUM_ZERO;
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

#if (ECUM_SET_PROGRAMMABLE_INTERRUPTS == STD_ON)
    /*
     * EcuM_AL_SetProgrammableInterrupts shall set the interrupts on
     * ECUs with programmable interrupts.
     */
    EcuM_AL_SetProgrammableInterrupts();
#endif

    /*
     * Driver initialization and hardware related startup activity for
     * loading postbuild configuration data
     */
    /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "This api is used for initialize modules in list zero, if user doesn't configure for this section, this api will be left empty" */
    EcuM_AL_DriverInitZero();

    /* Get the configuration pointer into the global variable */
    EcuM_ptrEcuMConfigPtr = EcuM_DeterminePbConfiguration();

    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    /* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Defensive programming" */
    /* polyspace-begin MISRA-C3:2.1 [Justified:Medium] "Defensive programming" */
    /* polyspace-begin MISRA-C3:14.3 [Justified:Medium] "Defensive programming" */
    if (EcuM_ptrEcuMConfigPtr == NULL_PTR)
    /* polyspace +1 CWE:1071 [Justified:Low] "This part of code for NULL check" */
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      (void)EcuM_DetReportError(ECUM_INIT_SID, ECUM_E_PARAM_POINTER);
#endif
    }
    /* polyspace-end DEFECT:DEAD_CODE */
    /* polyspace-end MISRA-C3:2.1 */
    /* polyspace-end MISRA-C3:14.3 */
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Get the index of Hash array from PB configuration structure */
      /*  Fix for Run time error orange -150910 BSH  */
      hashIndex = (uint8)ECUM_ZERO;

      /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
      /* polyspace-begin MISRA-C3:D4.14 [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using" */
      /* polyspace-begin RTE:IDP [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using" */
      /* polyspace-begin RTE:NIP [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using" */
      if (EcuM_ptrEcuMConfigPtr->ptrEcuMConfigConsistencyHash != NULL_PTR)
      {
        /* Update the pointer with Hash array */
        ptrLcfgHashValue = &EcuM_LcfgHashValue[hashIndex];

        i                = (uint32)ECUM_ZERO;

        /* Check Consistency of Configuration Data */
        while (i < (uint32)ECUM_NO_OF_HASH_SEGMENTS)
        {
          /* polyspace +2 RTE:NIV [Not a defect:Low] "Initial value of index is zero as above" */
          if (ptrLcfgHashValue[i] != EcuM_ptrEcuMConfigPtr->ptrEcuMConfigConsistencyHash[i])
          {
            EcuM_ErrorHook((uint16)ECUM_E_CONFIGURATION_DATA_INCONSISTENT);

            /* To come out of FOR loop */
            i = (uint32)ECUM_NO_OF_HASH_SEGMENTS;
          }
          i++;
        }

        /*
         * Driver initialization and hardware related startup activity for
         * loading postbuild configuration data
         */
        EcuM_AL_DriverInitOne();

        /* Init Callout For After Mcal Init */
        /* polyspace +1 MISRA-C3:2.2 [Justified:Medium] "Scope to be implemented by user" */
        EcuM_PostInit();

        /*
         * Driver initialization and other hardware-related startup activities
         * in case of a power on reset
         */
        /* Update Reset reason */
        EcuM_ResetReason = Mcu_GetResetReason();
        EcuM_CheckResetReason(EcuM_ResetReason);

        EcuM_SleepModeId = ECUM_INVALID_SLEEPMODEID;

        /* polyspace-begin RTE:NIV [Not a defect:Low] "EcuM_ptrEcuMConfigPtr is updated via API EcuM_DeterminePbConfiguration" */
        if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ptrEcuMConfigPtr->EcuMDefaultState)
        {
          /* Select Default shutdown target and index to Sleep mode */
          (void)EcuM_SelectShutdownTarget(EcuM_ptrEcuMConfigPtr->EcuMDefaultState,
                                          EcuM_ptrEcuMConfigPtr->EcuMDefaultSleepMode);

          result = EcuM_SearchMode(&sleepModeIndex, EcuM_ptrEcuMConfigPtr->EcuMDefaultSleepMode);
          if (TRUE == result)
          {
            EcuM_SleepModeId = (uint16)sleepModeIndex;
          }
        } /* @ end if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ptrEcuMConfigPtr->EcuMDefaultState) */
        else if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ptrEcuMConfigPtr->EcuMDefaultState)
        {
          /* Select Default shutdown target and Index to Reset mode */
          (void)EcuM_SelectShutdownTarget(EcuM_ptrEcuMConfigPtr->EcuMDefaultState,
                                          EcuM_ptrEcuMConfigPtr->EcuMDefaultResetMode);
        } /* @ end if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ptrEcuMConfigPtr->EcuMDefaultState) */
        else
        {
          /* Select Default shutdown target and Index to zero */
          (void)EcuM_SelectShutdownTarget(EcuM_ptrEcuMConfigPtr->EcuMDefaultState, (uint8)ECUM_ZERO);
        } /*
           * @ end if
           * (ECUM_SHUTDOWN_TARGET_SLEEP != EcuM_ptrEcuMConfigPtr->EcuMDefaultState) ||
           * (ECUM_SHUTDOWN_TARGET_RESET != EcuM_ptrEcuMConfigPtr->EcuMDefaultState)
           */
        /* polyspace-end RTE:NIV [Not a defect:Low] "EcuM_ptrEcuMConfigPtr is updated via API EcuM_DeterminePbConfiguration" */

#if (STD_ON == ECUM_RESET_LOOP_DETECTION)
        EcuM_LoopDetection();
#endif
      } /* @ end if (EcuM_ptrEcuMConfigPtr->ptrEcuMConfigConsistencyHash != NULL_PTR) */
      /* polyspace-end MISRA-C3:D4.14 [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using" */
      /* polyspace-end RTE:NIP [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using" */
      /* polyspace-end RTE:IDP [Not a defect:Low] "EcuM_ptrEcuMConfigPtr will be checked before using and not outside" */
      /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    } /* @ end if (EcuM_ptrEcuMConfigPtr != NULL_PTR) */
  }
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  else
  {
    /* Get the configuration pointer into the global variable */
    EcuM_ptrEcuMConfigPtr = EcuM_DeterminePbConfiguration();
  }
#endif

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  if (coreId == OS_CORE_ID_MASTER)
  {
    /* StartCore exclude master core */
    for (coreIdx = (uint8)ECUM_ZERO; coreIdx < ECUM_NO_OF_CORES; coreIdx++)
    {
      if (EcuM_CoreID[coreIdx] != OS_CORE_ID_MASTER)
      {
        StartCore(EcuM_CoreID[coreIdx], &status);

        if (status != E_OK)
        /* polyspace +1 CWE:1071 [Justified:Low] "Condition is changed by user configuration" */
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          (void)EcuM_DetReportError(ECUM_INIT_SID, ECUM_E_START_CORE_FAILED);
#endif
        }
      }
    }
  } /* @ end if (coreId == OS_CORE_ID_MASTER) */

  EcuM_AL_DriverInitCoreWise_PreOs(coreId);
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

  /* Start the OS with default application mode */
  /* polyspace +1 MISRA-C3:14.3 [Justified:Medium] "Condition is changed by user configuration" */
  if (EcuM_ptrEcuMConfigPtr != NULL_PTR)
  {
    /* request start OS */
    /* polyspace +2 RTE:NIV [Not a defect:Low] "The pointer has checked for not NULL." */
    /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
    StartOS(
        EcuM_ptrEcuMConfigPtr
            ->EcuMDefaultAppMode); /* polyspace MISRA-C3:D4.14 [Justified:Low] "The pointer has checked for not NULL." */
  }
  /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code is intentionally left empty" */
  else
  /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
  {
    /* do nothing. Already had EcuM_DetReportError(ECUM_INIT_SID, ECUM_E_PARAM_POINTER) */
  }
  /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code is intentionally left empty" */
}

/*******************************************************************************
** Function Name        : EcuM_GoDownHaltPoll                                 **
**                                                                            **
** Service ID           : 0x2c                                                **
**                                                                            **
** Description          : Instructs the ECU State Manager module to go into a **
**                        sleep mode, Reset or OFF depending on the           **
**                        previously selected shutdown target.                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : caller                                              **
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
**                          EcuM_InitStatus                                   **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, EcuM_DetReportError,           **
**                          EcuM_PreSleep, EcuM_GoSleepSeq,                   **
**                          EcuM_GoHaltSequence, EcuM_GoPollSequence,         **
**                          EcuM_PostSleep, EcuM_GoDownSequence               **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:calls [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +1 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoDownHaltPoll(uint16 caller)
{
  boolean callerFlag;
  /* Variable to store the array index where the user is present */
  uint8 goDownUserInd;
  /* Local variable for return value */
  Std_ReturnType stdRetVal;
  /* index value of sleep mode */
  uint8 sleepModeIndex;
  /* status of sleep mode */
  boolean sleepModeValid;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* flag of master core */
  boolean isMasterCore;
#endif

  /* set init value of sleep mode */
  sleepModeIndex = (uint8)ECUM_ZERO;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  } /* @ end if (ECUM_UNINITIALIZED == EcuM_InitStatus) */
  else
  {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    /* Local variable for master core result */
    isMasterCore = EcuM_IsMasterCore();
    if (TRUE != isMasterCore)
    {
      stdRetVal = (Std_ReturnType)E_OK;
    }
    else
#endif
    {
      /* Go Halt or Poll */
      if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
      {
        /* Pre-sleep */
        EcuM_PreSleep();

        /* Enable data protection */
        SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION();

        /* Update Next recent shutdown Target state */
        EcuM_LastShutdown.NextRecentTarget        = EcuM_LastShutdown.MostRecentTarget;

        /* Update Last/Most Recent shutdown Target state */
        EcuM_LastShutdown.MostRecentTarget        = EcuM_ShutdownCauseTarget.SelectShutdownTarget;
        EcuM_LastShutdown.NextRecentShutDownCause = EcuM_LastShutdown.MostRecentShutDownCause;
        EcuM_LastShutdown.MostRecentShutDownCause = EcuM_ShutdownCauseTarget.ShutdownCause;

        /* Update Next recent sleep mode id */
        EcuM_LastShutdown.NextRecentSlpModeId     = EcuM_LastShutdown.MostRecentSlpModeId;
        EcuM_LastShutdown.MostRecentSlpModeId     = EcuM_ShutdownCauseTarget.SleepMode;

        /* Disable data protection */
        SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION();

        /* Go Sleep Sequence */
        sleepModeValid = EcuM_GoSleepSeq(&sleepModeIndex);

        if (TRUE == sleepModeValid)
        {
          /* Restore Sleep Mode Index */
          EcuM_SleepModeId = (uint16)sleepModeIndex;

          /*
           * While in transition to sleep, if there is a wakeup source, start
           * wakeup reaction sequence and do not enter halt or poll sequence
           */
          if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
          {
            EcuM_WakeupRestartSeq();

            /* Set stdRetVal to E_OK */
            stdRetVal = (Std_ReturnType)E_OK;
          }
          else
          {
            /* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Reachable code by configuration change" */
            /* polyspace-begin MISRA-C3:2.1 [Justified:Medium] "Reachable code by configuration change" */
            /* polyspace-begin MISRA-C3:14.3 [Justified:Medium] "Reachable code by configuration change" */
            /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
            /* polyspace +1 CWE:561 CWE:570 CWE:571 [Justified:Low] "Reachable code by configuration change" */
            if (TRUE == EcuM_SleepModes[sleepModeIndex].SleepModeSuspnd)
            {
              /* Go Halt sequence*/
              stdRetVal = EcuM_GoHaltSequence(sleepModeIndex);
            }
            else
            {
              /* Go Poll sequence */
              stdRetVal = EcuM_GoPollSequence(sleepModeIndex);
            }

            /* polyspace-end DEFECT:DEAD_CODE */
            /* polyspace-end MISRA-C3:2.1 */
            /* polyspace-end MISRA-C3:14.3 */
            /* polyspace-end RTE:UNR */
          } /*
             * @ end if
             * ((EcuM_ValidatedWakeupEvents == ECUM_NO_EVENTS) &&
             * (EcuM_PendingWakeupEvents == ECUM_NO_EVENTS))
             */
        } /* @ end if (TRUE == sleepModeValid) */
        else
        {
          EcuM_SleepModeId = ECUM_INVALID_SLEEPMODEID;

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_UNKNOWN_SLEEP_MODE);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        } /* @ end if (TRUE != sleepModeValid) */

        /* polyspace +1 MISRA-C3:14.3 [Justified:Medium] "Condition is changed by user configuration" */
        /* Post sleep sequence */
        EcuM_PostSleep(stdRetVal);
      }
      else if ((ECUM_SHUTDOWN_TARGET_OFF == EcuM_ShutdownCauseTarget.SelectShutdownTarget) ||
               (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget))
      {
        /* Go Down */
        /* polyspace +2 CERT-C:INT31-C [Justified:Low] "Conversion cannot be overflow since the value is within 0-255 as align to Parameter Definition" */
        /* polyspace +1 DEFECT:UINT_CONV_OVFL [Justified:Low] "Conversion cannot be overflow since the value is within 0-255 as align to Parameter Definition" */
        callerFlag = EcuM_SearchGoDownUser(&goDownUserInd, (EcuM_UserType)caller);

        ECUM_UNUSED(goDownUserInd);

        /* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Reachable code by configuration change" */
        /* polyspace-begin MISRA-C3:2.1 [Justified:Medium] "Reachable code by configuration change" */
        /* polyspace-begin MISRA-C3:14.3 [Justified:Medium] "Reachable code by configuration change" */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
        /* polyspace +1 CWE:561 CWE:570 CWE:571 [Justified:Low] "Reachable code by configuration change" */
        if (TRUE == callerFlag)
        {
          stdRetVal = EcuM_GoDownSequence();
        }
        else
        {
          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        /* polyspace-end DEFECT:DEAD_CODE */
        /* polyspace-end MISRA-C3:2.1 */
        /* polyspace-end MISRA-C3:14.3 */
        /* polyspace-end RTE:UNR */
      } /*
         * @ end if
         * ((ECUM_SHUTDOWN_TARGET_OFF == EcuM_ShutdownCauseTarget.SelectShutdownTarget) ||
         * (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget))
         */
      else
      {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
        /* Report to DET */
        (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_INVALID_SHUTDOWNTARGET);
#endif

        /* Set stdRetVal to E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
    } /* @ end if (TRUE == isMasterCore) */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_Shutdown                                       **
**                                                                            **
** Service ID           : 0x02                                                **
**                                                                            **
** Description          : Typically called from the shutdown hook,            **
**                        this function takes over execution control and will **
**                        carry out GO OFF II activities.                     **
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
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_ShutdownCauseTarget         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_OnGoOffTwo,             **
**                          EcuM_AL_SwitchOff, EcuM_AL_Reset,                 **
**                          EcuM_IsMasterCore                                 **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_Shutdown(void)
{
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  boolean isMasterCore;

  /* Local variable for master core result */
  isMasterCore = EcuM_IsMasterCore();
#endif

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  /* polyspace +1 CWE:1071 [Justified:Low] "This part of code for initialization" */
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SHUTDOWN_SID, ECUM_E_UNINIT);
#endif
  }
  else /* @ end if (ECUM_UNINITIALIZED == EcuM_InitStatus) */
  {
    /* Indicate entry of shutdown state */
    EcuM_OnGoOffTwo();

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    if (TRUE == isMasterCore)
#endif
    {
      /* Is the shutdown target RESET */
      if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
      {
        /* The shutdown target RESET is implemented by EcuM_AL_Reset callout */
        /* polyspace +2 CERT-C:INT31-C [Justified:low] "The conversion is safe because the value is within 0-255 as align to Parameter Definition" */
        /* polyspace +1 DEFECT:UINT_CONV_OVFL [Justified:low] "The conversion is safe because the value is within 0-255 as align to Parameter Definition" */
        EcuM_AL_Reset((EcuM_ResetType)EcuM_ShutdownCauseTarget.ResetMode);
      }
      /* Shutdown target OFF */
      else if (ECUM_SHUTDOWN_TARGET_OFF == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
      {
        /* The shutdown target OFF is implemented by EcuM_AL_Switchoff callout */
        EcuM_AL_SwitchOff();
      }
      else
      {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
        /* Report to DET */
        (void)EcuM_DetReportError(ECUM_SHUTDOWN_SID, ECUM_E_INVALID_SHUTDOWNTARGET);
#endif

        /* Force Sw Reset */
        EcuM_AL_Reset((uint8)ECUM_INVALID_SHUTDOWN);
      }
    } /* @ end if (TRUE == isMasterCore) */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */
}

/*******************************************************************************
** Function Name        : EcuM_SelectShutdownTarget                           **
**                                                                            **
** Service ID           : 0x06                                                **
**                                                                            **
** Description          : EcuM_SelectShutdownTarget selects the shutdown      **
**                        target. EcuM_SelectShutdownTarget is part of the    **
**                        ECU Manager Module port interface.                  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : shutdownTarget, shutdownMode                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_ShutdownCauseTarget         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_SearchMode              **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_SelectShutdownTarget(EcuM_ShutdownTargetType shutdownTarget, EcuM_ShutdownModeType shutdownMode)
{
  /* Status flag to check if the search was successful */
  boolean status;
  /* Index value of EcuM mode*/
  uint8 modeIndex;
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code depend on the calling of EcuM_Init function" */
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
/* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code depend on the calling of EcuM_Init function" */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNTARGET_SID, ECUM_E_UNINIT);
#endif

    /* Update Return Value */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
  else
  {
    /* Is the shutdownTarget other than SLEEP/RESET/OFF */
    if ((ECUM_SHUTDOWN_TARGET_SLEEP != shutdownTarget) && (ECUM_SHUTDOWN_TARGET_RESET != shutdownTarget) &&
        (ECUM_SHUTDOWN_TARGET_OFF != shutdownTarget))
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNTARGET_SID, ECUM_E_STATE_PAR_OUT_OF_RANGE);
#endif

      /* Update Return Value */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    } /*
       * end if
       * ((ECUM_SHUTDOWN_TARGET_SLEEP != shutdownTarget) &&
       * (ECUM_SHUTDOWN_TARGET_RESET != shutdownTarget) &&
       * (ECUM_SHUTDOWN_TARGET_OFF != shutdownTarget))
       */
    else
    {
      /* Enable data protection */
      SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION();

      /*
       * Update EcuM_ShutdownCauseTarget.SelectShutdownTarget
       * with shutdownTarget
       */
      EcuM_ShutdownCauseTarget.SelectShutdownTarget = shutdownTarget;

      /* Disable data protection */
      SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION();

      /* Update status for shutdownMode */
      status = EcuM_SearchMode(&modeIndex, shutdownMode);

      if (ECUM_SHUTDOWN_TARGET_SLEEP == shutdownTarget)
      {
        /* Is 'shutdownMode' invalid */
        if (FALSE == status)
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNTARGET_SID, ECUM_E_INVALID_PAR);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        } /* @ end if (FALSE == status) */
        else
        {
          /* Enable data protection */
          SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION();

          /* Update the SLEEP / RESET shutdownMode */
          EcuM_ShutdownCauseTarget.SleepMode = shutdownMode;

          /* Disable data protection */
          SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION();

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        } /* @ end if (FALSE != status) */
      } /* @ end if (ECUM_SHUTDOWN_TARGET_SLEEP == shutdownTarget) */
      else if (ECUM_SHUTDOWN_TARGET_RESET == shutdownTarget)
      {
        /* Is 'shutdownMode' invalid */
        if (FALSE == status)
        {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNTARGET_SID, ECUM_E_INVALID_PAR);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        } /* @ end if (FALSE == status) */
        else
        {
          /* Enable data protection */
          SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION();

          /* Update the SLEEP / RESET shutdownMode */
          EcuM_ShutdownCauseTarget.ResetMode = shutdownMode;

          /* Disable data protection */
          SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION();

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        } /* @ end else (FALSE == status) */
      } /* @ end else if (ECUM_SHUTDOWN_TARGET_RESET == shutdownTarget) */
      else
      {
        /*
         * if shutdownTarget is ECUM_SHUTDOWN_TARGET_OFF,
         * shutdownMode is not updated
         */

        /* Set stdRetVal to E_OK */
        stdRetVal = (Std_ReturnType)E_OK;
      }
    } /*
       * @ end if
       * ((ECUM_SHUTDOWN_TARGET_SLEEP == shutdownTarget) ||
       * (ECUM_SHUTDOWN_TARGET_RESET == shutdownTarget) ||
       * (ECUM_SHUTDOWN_TARGET_OFF == shutdownTarget))
       */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */

  /* Return E_OK or E_NOT_OK */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetShutdownTarget                              **
**                                                                            **
** Service ID           : 0x09                                                **
**                                                                            **
** Description          : This function returns always the selected shutdown  **
**                      : target as set by EcuM_SelectShutdownTarget          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : shutdownTarget, shutdownMode                        **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownCauseTarget, EcuM_InitStatus,        **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_GetShutdownTarget(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, ECUM_APPL_DATA) shutdownTarget,
                       P2VAR(EcuM_ShutdownModeType, AUTOMATIC, ECUM_APPL_DATA) shutdownMode)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /*Report to DET */
    (void)EcuM_DetReportError(ECUM_GETSHUTDOWNTARGET_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
  else
  {
    /* Is shutdownTarget null pointer */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    if (shutdownTarget == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Update the shutdownTarget */
      /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
      *shutdownTarget =
          EcuM_ShutdownCauseTarget
              .SelectShutdownTarget; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

      /* Is the selected shutdown shutdownTarget SLEEP */
      if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
      {
        /* Is shutdownMode null pointer */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        if (shutdownMode == NULL_PTR)
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_GETSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        else
        {
          /* Update with current shutdownMode index */
          /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
          *shutdownMode =
              EcuM_ShutdownCauseTarget
                  .SleepMode; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        }
      } /* @ end if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ShutdownCauseTarget.SelectShutdownTarget) */
      else if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
      {
        /* Is shutdownMode null pointer */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        if (shutdownMode == NULL_PTR)
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_GETSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        else
        {
          /* Update with current shutdownMode index */
          /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
          *shutdownMode =
              EcuM_ShutdownCauseTarget
                  .ResetMode; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        }
      } /* @ end if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget) */
      else
      {
        /* Set stdRetVal to E_OK */
        stdRetVal = (Std_ReturnType)E_OK;
      }
    }
  }

  /* Return stdRetVal */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetLastShutdownTarget                          **
**                                                                            **
** Service ID           : 0x08                                                **
**                                                                            **
** Description          : EcuM_GetLastShutdownTarget returns the shutdown     **
**                        target of the previous shutdown process.            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : shutdownTarget, shutdownMode                        **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_LastShutdown, EcuM_InitStatus                **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_GetLastShutdownTarget(P2VAR(EcuM_ShutdownTargetType, AUTOMATIC, ECUM_APPL_DATA) shutdownTarget,
                           P2VAR(EcuM_ShutdownModeType, AUTOMATIC, ECUM_APPL_DATA) shutdownMode)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /*Report to DET */
    (void)EcuM_DetReportError(ECUM_GETLASTSHUTDOWNTARGET_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
  else
  {
    /* Is shutdownTarget null pointer */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    if (shutdownTarget == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETLASTSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Update the shutdownTarget with last shutdown shutdownTarget */
      /* polyspace +2 RTE:OF [Not a defect:Low] "The pointer has checked for not NULL." */
      /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
      *shutdownTarget =
          EcuM_LastShutdown
              .MostRecentTarget; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

      /* Is shutdown shutdownTarget SLEEP */
      if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_LastShutdown.MostRecentTarget)
      {
        /* Is shutdownMode null pointer */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        if (shutdownMode == NULL_PTR)
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_GETLASTSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        else
        {
          /* Update with last shutdownMode index */
          /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
          *shutdownMode =
              EcuM_LastShutdown
                  .MostRecentSlpModeId; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        }
      } /* @ end if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_LastShutdown.MostRecentTarget) */
      else if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_LastShutdown.MostRecentTarget)
      {

        /* Is shutdownMode null pointer */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        if (shutdownMode == NULL_PTR)
        {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
          /* Report to DET */
          (void)EcuM_DetReportError(ECUM_GETLASTSHUTDOWNTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

          /* Set stdRetVal to E_NOT_OK */
          stdRetVal = (Std_ReturnType)E_NOT_OK;
        }
        /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
        else
        {
          /* Update with last shutdownMode index */
          /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
          *shutdownMode =
              EcuM_LastShutdown
                  .MostRecentRstModeId; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

          /* Set stdRetVal to E_OK */
          stdRetVal = (Std_ReturnType)E_OK;
        }
      } /* End of if (EcuM_LastShutdown.MostRecentTarget is
         * ECUM_SHUTDOWN_TARGET_RESET) */
      else
      {
        /* Set stdRetVal to E_OK */
        stdRetVal = (Std_ReturnType)E_OK;
      }
    }
  }

  /* Return stdRetVal */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_SelectShutdownCause                            **
**                                                                            **
** Service ID           : 0x1b                                                **
**                                                                            **
** Description          : This routine is intended for primary use in STARTUP **
**                      : or RUN state. The return value describes the ECU    **
**                      : state from which the last wakeup or power up        **
**                      : occurred. This function shall return always the same**
**                      : value until the next shutdown                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : target                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownCauseTarget, EcuM_InitStatus         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_SearchShutdownCause,    **
**                          SchM_Enter_EcuM_SHUTDOWN_CAUSE,                   **
**                          SchM_Exit_EcuM_SHUTDOWN_CAUSE                     **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_SelectShutdownCause(EcuM_ShutdownCauseType target)
{
  boolean status;
  uint8 causeIndex;

  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /*Report to DET */
    (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNCAUSE_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    status = EcuM_SearchShutdownCause(&causeIndex, target);

    if (FALSE == status)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_SELECTSHUTDOWNCAUSE_SID, ECUM_E_INVALID_PAR);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    } /* @ end if (FALSE == status) */
    else
    {
      /* Enable data protection */
      SchM_Enter_EcuM_SHUTDOWN_CAUSE();
      /* Update the shutdown cause */
      EcuM_ShutdownCauseTarget.ShutdownCause = target;
      /* Disable data protection  */
      SchM_Exit_EcuM_SHUTDOWN_CAUSE();

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    } /* @ end if (FALSE != status) */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */

  /* Return stdRetVal */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetShutdownCause                               **
**                                                                            **
** Service ID           : 0x1c                                                **
**                                                                            **
** Description          : This routine is intended for primary use in STARTUP **
**                      : or RUN state. The return value describes the ECU    **
**                      : state from which the last wakeup or power up        **
**                      : occurred. This function shall return always the same**
**                      : value until the next shutdown                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : shutdownCause                                       **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : The ECU state manager must be initialized.          **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownCauseTarget, EcuM_InitStatus         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_GetShutdownCause(P2VAR(EcuM_ShutdownCauseType, AUTOMATIC, ECUM_APPL_DATA) shutdownCause)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /*Report to DET */
    (void)EcuM_DetReportError(ECUM_GETSHUTDOWNCAUSE_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* Is shutdownCause null pointer */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    if (shutdownCause == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETSHUTDOWNCAUSE_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Update the current shutdown cause */
      /* polyspace +1 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
      *shutdownCause =
          EcuM_ShutdownCauseTarget
              .ShutdownCause; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }

  /* Return stdRetVal */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetPendingWakeupEvents                         **
**                                                                            **
** Service ID           : 0x0d                                                **
**                                                                            **
** Description          : This routine is responsible for returning the       **
**                        wakeup events, which have been set but not yet      **
**                        validated                                           **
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
** Return parameter     : EcuM_PendingWakeupEvents                            **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_PendingWakeupEvents         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(EcuM_WakeupSourceType, ECUM_CODE) EcuM_GetPendingWakeupEvents(void)
{
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code depend on the calling of EcuM_Init function" */

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETPENDINGWAKEUPEVENTS_SID, ECUM_E_UNINIT);
  }

/* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code depend on the calling of EcuM_Init function" */
#endif

  /* Return pending wakeup events */
  return (EcuM_PendingWakeupEvents);
}

/*******************************************************************************
** Function Name        : EcuM_ClearWakeupEvent                               **
**                                                                            **
** Service ID           : 0x16                                                **
**                                                                            **
** Description          : This routine is responsible for clearing all wake up**
**                        events like pending, validated and expired events.  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant, Non-Interruptible                    **
**                                                                            **
** Input Parameters     : sources                                             **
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
**                          EcuM_InitStatus, EcuM_ValidatedWakeupEvents,      **
**                          EcuM_PendingWakeupEvents, EcuM_WakeupStatus,      **
**                          EcuM_ExpiredWakeupEvents, EcuM_WakeupCounter,     **
**                          EcuM_WakeupSource                                 **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, BswM_EcuM_CurrentWakeup      **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_ClearWakeupEvent(EcuM_WakeupSourceType sources)
{
  /* Variable used as index for wakeupSource structure array */
  uint8 sourceIndex;
  EcuM_WakeupSourceType wkSrcMask;
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  boolean searchResult;
  searchResult = FALSE;
#endif
  wkSrcMask = sources;

  /* Is module not initialized */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Call this API before EcuM initialized shall make the condition false" */
  /* polyspace +2 CWE:1071 [Justified:Low] "This part of code for initialization" */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_CLEARWAKEUPEVENT_SID, ECUM_E_UNINIT);
#endif
  }
  /* polyspace-end RTE:UNR [Not a defect:Low] "Call this API before EcuM initialized shall make the condition false" */

  /* Module is initialized */
  else
  {
    /* To enable data protection */
    SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();
    /* clear validated event */
    EcuM_ValidatedWakeupEvents &= (EcuM_WakeupSourceType)(~sources);
    /* clear pending event */
    EcuM_PendingWakeupEvents &= (EcuM_WakeupSourceType)(~sources);
    /* clear Expired event */
    EcuM_ExpiredWakeupEvents &= (EcuM_WakeupSourceType)(~sources);
    /* To disable data protection */
    SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

    /* set index value to check all wakeup source */
    sourceIndex = ECUM_ZERO;

    while (sourceIndex < ECUM_NO_OF_WAKEUPSOURCES)
    {
      /* polyspace +2 RTE:UNR [Not a defect:Low] "the value of any source which is not exist in EcuM configuration shall make the condition false" */
      if ((sources & EcuM_WakeupSource[sourceIndex].WakeupSourceId) == EcuM_WakeupSource[sourceIndex].WakeupSourceId)
      {
        /* To enable data protection */
        SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

        /* polyspace<RTE: OBAI : Not a defect : No Action Planned > index has been checked */
        /* polyspace<MISRA-C:21.1:Not a defect:Justify with annotations> index has been checked */
        /* Clear Counter */
        EcuM_WakeupCounter[sourceIndex] = (uint16)ECUM_ZERO;

        /* polyspace<RTE: OBAI : Not a defect : No Action Planned > index has been checked */
        /* polyspace<MISRA-C:21.1:Not a defect:Justify with annotations> index has been checked */
        /* Updating Status as None */
        EcuM_WakeupStatus[sourceIndex]  = ECUM_WKSTATUS_NONE;

        /* To exit data protection */
        SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
        /* set flag for request source valid */
        searchResult = TRUE;
#endif

        wkSrcMask &= (~(EcuM_WakeupSource[sourceIndex].WakeupSourceId));

        /* Indicate current status of Wakeup source */
        BswM_EcuM_CurrentWakeup(EcuM_WakeupSource[sourceIndex].WakeupSourceId, ECUM_WKSTATUS_NONE);
      } /* @ end if ((sources & EcuM_WakeupSource[sourceIndex].WakeupSourceId) ==
           EcuM_WakeupSource[sourceIndex].WakeupSourceId) */

      /* polyspace-begin RTE:UNR [Not a defect:Low] "the value of wkSrcMask shall be clear after wakeup event is validated" */
      if (wkSrcMask == ECUM_ZERO)
      {
        /* Exit check wakeup source */
        sourceIndex = ECUM_NO_OF_WAKEUPSOURCES;
      }
      /* polyspace-end RTE:UNR [Not a defect:Low] "the value of wkSrcMask shall be clear after wakeup event is validated" */
      else
      {
        /* Increase index for check wakeup source */
        sourceIndex++;
      }
    } /* end while (sourceIndex < ECUM_NO_OF_WAKEUPSOURCES) */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* polyspace-begin RTE:UNR [Not a defect:Low] "the value of any source which is not exist in EcuM configuration shall make the condition false" */
    if (FALSE == searchResult)
    {
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_CLEARWAKEUPEVENT_SID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
    }
/* polyspace-end RTE:UNR [Not a defect:Low] "the value of any source which is not exist in EcuM configuration shall make the condition false" */
#endif
  }
}

/*******************************************************************************
** Function Name        : EcuM_GetValidatedWakeupEvents                       **
**                                                                            **
** Service ID           : 0x15                                                **
**                                                                            **
** Description          : This routine is responsible for returning all the   **
**                        wakeup events that have passed the validation.      **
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
** Return parameter     : EcuM_ValidatedWakeupEvents                          **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_ValidatedWakeupEvents       **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(EcuM_WakeupSourceType, ECUM_CODE) EcuM_GetValidatedWakeupEvents(void)
{
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETVALIDATEDWAKEUPEVENTS_SID, ECUM_E_UNINIT);
  }
#endif

  /* Return validated wakeup events */
  return (EcuM_ValidatedWakeupEvents);
}

/*******************************************************************************
** Function Name        : EcuM_GetExpiredWakeupEvents                         **
**                                                                            **
** Service ID           : 0x19                                                **
**                                                                            **
** Description          : This routine is responsible for returning all the   **
**                        wakeup events that have been set but failed the     **
**                        validation. Events that do not need validation must **
**                        never be reported by this function.                 **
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
** Return parameter     : EcuM_ExpiredWakeupEvents                            **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_ExpiredWakeupEvents         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(EcuM_WakeupSourceType, ECUM_CODE) EcuM_GetExpiredWakeupEvents(void)
{
#if (STD_ON == ECUM_DEV_ERROR_DETECT)

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETEXPIREDWAKEUPEVENTS_SID, ECUM_E_UNINIT);
  }
#endif

  /* Return expired wakeup events */
  return (EcuM_ExpiredWakeupEvents);
}

/*******************************************************************************
** Function Name      : EcuM_SelectBootTarget                                 **
**                                                                            **
** Service ID         : 0x12                                                  **
**                                                                            **
** Description        : EcuM_SelectBootTarget selects a boot target.          **
**                      EcuM_SelectBootTarget is part of the ECU Manager      **
**                      Module port interface.                                **
**                                                                            **
** Sync/Async         : Synchronous                                           **
**                                                                            **
** Re-entrancy        : Reentrant                                             **
**                                                                            **
** Input Parameters   : target                                                **
**                                                                            **
** InOut parameter    : None                                                  **
**                                                                            **
** Output Parameters  : None                                                  **
**                                                                            **
** Return parameter   : Std_ReturnType (E_OK or E_NOT_OK)                     **
**                                                                            **
** Preconditions      : The ECU state manager must be initialized.            **
**                                                                            **
** Remarks            : Global Variable(s) :                                  **
**                        EcuM_InitStatus, EcuM_ShutdownCauseTarget           **
**                    : Function(s) invoked:                                  **
**                        EcuM_DetReportError                                 **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_SelectBootTarget(EcuM_BootTargetType target)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SELECTBOOTTARGET_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    if ((target != ECUM_BOOT_TARGET_APP) && (target != ECUM_BOOT_TARGET_OEM_BOOTLOADER) &&
        (target != ECUM_BOOT_TARGET_SYS_BOOTLOADER))
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_SELECTBOOTTARGET_SID, ECUM_E_STATE_PAR_OUT_OF_RANGE);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
      /* Enable data protection */
      SchM_Enter_EcuM_BOOT_TARGET_PROTECTION();

      /* Update the boot target */
      EcuM_ShutdownCauseTarget.BootTarget = target;

      /* Disable data protection */
      SchM_Exit_EcuM_BOOT_TARGET_PROTECTION();

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }

  /* Return E_OK or E_NOT_OK */
  return stdRetVal;
}

/*******************************************************************************
** Function Name      : EcuM_GetBootTarget                                    **
**                                                                            **
** Service ID         : 0x13                                                  **
**                                                                            **
** Description        : EcuM_GetBootTarget returns the current boot target.   **
**                      EcuM_GetBootTarget is part of the ECU Manager Module  **
**                      port interface.                                       **
**                                                                            **
** Sync/Async         : Synchronous                                           **
**                                                                            **
** Re-entrancy        : Reentrant                                             **
**                                                                            **
** Input Parameters   : None                                                  **
**                                                                            **
** InOut parameter    : None                                                  **
**                                                                            **
** Output Parameters  : target                                                **
**                                                                            **
** Return parameter   : Std_ReturnType (E_OK or E_NOT_OK)                     **
**                                                                            **
** Preconditions      : The ECU state manager must be initialized.            **
**                                                                            **
** Remarks            : Global Variable(s) referred in this function:         **
**                        EcuM_ShutdownCauseTarget, EcuM_InitStatus           **
**                    : Function(s) invoked:                                  **
**                        EcuM_DetReportError                                 **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GetBootTarget(P2VAR(EcuM_BootTargetType, AUTOMATIC, ECUM_APPL_DATA) target)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETBOOTTARGET_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* Is target null pointer */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    if (target == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETBOOTTARGET_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Update target with current boot target */
      /* polyspace +2 RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
      /* polyspace +1 MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */
      *target   = EcuM_ShutdownCauseTarget.BootTarget;

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }

  /* Return E_OK or E_NOT_OK */
  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_StartupTwo                                     **
**                                                                            **
** Service ID           : 0x1a                                                **
**                                                                            **
** Description          : In this state, the initialization of BSW modules    **
**                        which needs OS support is carried out               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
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
**                          EcuM_State, EcuM_ptrEcuMConfigPtr,                **
**                          EcuM_SyncAllcoresCount                            **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_IsMasterCore,           **
**                          GetCoreID, SchM_Init, BswM_Init, SchM_StartTiming,**
**                          BswM_EcuM_CurrentState, SchM_Start,               **
**                          EcuM_AL_DriverInitCoreWise_PostOs                 **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calls [Not a defect:Low] "This is a standard function for a specific feature" */
FUNC(void, ECUM_CODE) EcuM_StartupTwo(void)
{
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* Local variable for master core result */
  CoreIdType coreId;
#endif

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_STARTUPTWO_SID, ECUM_E_UNINIT);
  }

  /* Module is initialized */
  else
#endif
  {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    coreId = GetCoreID();
    /* Support to initialize modules per core */
    EcuM_AL_DriverInitCoreWise_PostOs(coreId);
#endif

    SchM_Start();

    if (EcuM_ptrEcuMConfigPtr != NULL_PTR)
    {
      /* polyspace-begin RTE:NIP [Not a defect:Low] "ptr points to a valid value and code is verified manually" */

      /* BswM Initialization */
      BswM_Init(EcuM_ptrEcuMConfigPtr->BswMConfig);
      /* SchM Initialization */
      SchM_Init(EcuM_ptrEcuMConfigPtr->SchMConfig);

      /* polyspace-end RTE:NIP [Not a defect:Low] */

      SchM_StartTiming(); /* parameter IN as void - refering to SchM SWS */
    }
    else
    /* polyspace-begin RTE:UNR [Not a defect:Low] "The part of code is intentionally left empty" */
    /* polyspace +1 CWE:1071 [Justified:Low] "The part of code is intentionally left empty" */
    {
      /* do nothing */
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "The part of code is intentionally left empty" */

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    if (OS_CORE_ID_MASTER == coreId)
    {
      /* Set EcuM state to StartUp Two */
      EcuM_State = ECUM_STATE_STARTUP_TWO;
      /* Add compare to max value before increase to bypass overflow static test */
      if (EcuM_SyncAllcoresCount < ECUM_NO_OF_CORES)
      {
        /* Increase os counter initialized */
        (void)GetSpinlock(ECUM_OS_SPINLOCK);
        EcuM_SyncAllcoresCount++;
        (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "The part of code is intentionally left empty" */
      {
        /* Do nothing */
      }
    }
    else
    {
      /* Add compare to max value before increase to bypass overflow static test */
      if (EcuM_SyncAllcoresCount < ECUM_NO_OF_CORES)
      {
        /* Increase os counter initialized */
        (void)GetSpinlock(ECUM_OS_SPINLOCK);
        EcuM_SyncAllcoresCount++;
        (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "The part of code is intentionally left empty" */
      {
        /* Do nothing */
      }
    }

    do
    /* polyspace +1 CWE:1071 [Justified:Low] "This part of code is waiting code to synchronize all core" */
    {
      /* Do nothing */
    } while (EcuM_SyncAllcoresCount < ECUM_NO_OF_CORES);
#else

    /* Set EcuM state to StartUp Two */
    EcuM_State = ECUM_STATE_STARTUP_TWO;

#endif

    BswM_EcuM_CurrentState(EcuM_State);
  }
}

/*******************************************************************************
** Function Name        : EcuM_MainFunction                                   **
**                                                                            **
** Service ID           : 0x18                                                **
**                                                                            **
** Description          : This Service is to implement all activities of ECU  **
**                        State manager while the OS is up and running.       **
**                                                                            **
** Sync/Async           : None                                                **
**                                                                            **
** Re-entrancy          : None                                                **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_PendingWakeupEvents,        **
**                          EcuM_ExpiredWakeupEvents, EcuM_WakeupSource,      **
**                          EcuM_WakeupCounter, EcuM_WakeupStatus,            **
**                        Function(s) invoked    :                            **
**                          EcuM_SlaveShutDownOrSleep, EcuM_DetReportError,   **
**                          GetCoreID, EcuM_StartWakeupSources,               **
**                          BswM_EcuM_CurrentWakeup, EcuM_StopWakeupSources,  **
**                          EcuM_ValidationProtocol                           **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
/* polyspace +1 CODE-METRIC:calls [Not a defect:Low] "This is a standard function for a specific feature" */
FUNC(void, ECUM_CODE) EcuM_MainFunction(void)
{
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* variable storage current core id */
  CoreIdType coreId;
#endif
  /* Local variable for index */
  uint8 wakeUpIndex;

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_MAINFUNCTION_SID, ECUM_E_UNINIT);
  }

  /* Module is initialized */
  else
#endif
  {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    /* Get the core id of currently running core  */
    coreId = GetCoreID();

    if (OS_CORE_ID_MASTER == coreId)
#endif
    {
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
      /* Handle EcuM clock */
      EcuM_IncrementTimer();
#endif

      /* Processing Pending wakeups in all states. if any pending events */
      if (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS)
      {
        EcuM_StartWakeupSources(EcuM_PendingWakeupEvents);

        /* To process timeout of all active wakeup sources */
        for (wakeUpIndex = (uint8)ECUM_ZERO; wakeUpIndex < ECUM_NO_OF_WAKEUPSOURCES; wakeUpIndex++)
        {
          /* To enable data protection */
          SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

          /* Is wakeup event pending */
          if (EcuM_WakeupStatus[wakeUpIndex] == ECUM_WKSTATUS_PENDING)
          {
            /* If Expired */
            if (EcuM_WakeupCounter[wakeUpIndex] == (uint16)ECUM_ZERO)
            {
              /* Update Status as Expired */
              EcuM_WakeupStatus[wakeUpIndex] = ECUM_WKSTATUS_EXPIRED;

              /* Clear corresponding Pending wakeup event */
              EcuM_PendingWakeupEvents &= (EcuM_WakeupSourceType)(~EcuM_WakeupSource[wakeUpIndex].WakeupSourceId);

              /* Update corresponding Expired wakeup event */
              EcuM_ExpiredWakeupEvents |= (EcuM_WakeupSource[wakeUpIndex].WakeupSourceId);

              /* To disable data protection */
              SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

              /* Indicate current status of Wakeup source */
              BswM_EcuM_CurrentWakeup(EcuM_WakeupSource[wakeUpIndex].WakeupSourceId, ECUM_WKSTATUS_EXPIRED);

              /*
               * Invoke callout to stop the given wakeup source after
               * unsuccessful wakeup validation
               */
              EcuM_StopWakeupSources(EcuM_WakeupSource[wakeUpIndex].WakeupSourceId);
            }
            else
            {
              /* Update validation timeout counter */
              EcuM_WakeupCounter[wakeUpIndex]--;

              /* To disable data protection */
              SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

              EcuM_ValidationProtocol();
            } /* @ end if (EcuM_WakeupCounter[WakeUpIndex] == (uint16)ECUM_ZERO) */
          }
          else
          {
            /* To disable data protection */
            SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();
          } /* @ end if (EcuM_WakeupStatus[wakeUpIndex] == ECUM_WKSTATUS_PENDING) */
        }
      } /* @ end if (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS) */
    } /* @ end if (OS_CORE_ID_MASTER == coreId) */
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    else
    {
      (void)EcuM_SlaveShutDownOrSleep(coreId);
    }
#endif
  }
}

/*******************************************************************************
** Function Name        : EcuM_SetRelWakeupAlarm                              **
**                                                                            **
** Service ID           : 0x22                                                **
**                                                                            **
** Description          : EcuM_SetRelWakeupAlarm sets a user's wakeup alarm   **
**                        relative to the current point in time.              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user, time                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK,                     **
**                          ECUM_E_EARLIER_ACTIVE, ECUM_E_PAST)               **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_MasterAlarm,                **
**                          EcuM_AlarmTime, EcuM_RunningTimer, EcuM_AlarmCycle**
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_SearchAlarmClockUser    **
*******************************************************************************/
/* polyspace-begin CERT-C:DCL37-C [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace-begin MISRA-C3:21.2 [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace +1 CODE-METRIC:calls [Not a defect:Low] "This is a standard function for a specific feature" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_SetRelWakeupAlarm(EcuM_UserType user, EcuM_TimeType time)
{
  /* polyspace-end MISRA-C3:21.2 CERT-C:DCL37-C */
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  /*
   * Local variable for return value
   * Variable to store the array index where the user is present
   */
  uint8 alarmUserInd;
  boolean searchResult;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SETRELWAKEUPALARM_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* To search index of a wakeup source */
    searchResult = EcuM_SearchAlarmClockUser(&alarmUserInd, user);

    /* Unknown wakeup event and Overflow check */
    if ((ECUM_FALSE == searchResult) || (time > (ECUM_UINT32_MAX - EcuM_RunningTimer)))
    {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      (void)EcuM_DetReportError(ECUM_SETRELWAKEUPALARM_SID, ECUM_E_INVALID_PAR);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
      if ((uint32)ECUM_ZERO == time)
      {
        /*
         * If the time is earlier than now,
         * shall not update the wakeup time and shall return ECUM_E_PAST
         */

        /* Set stdRetVal to ECUM_E_PAST */
        stdRetVal = (Std_ReturnType)ECUM_E_PAST;
      }
      /* polyspace +2 CERT-C:INT30-C [Not a defect:Low] "Overflow already checked in advance" */
      /* polyspace +1 DEFECT:UINT_OVFL [Justified:Low] "Overflow already checked in advance" */
      else if ((EcuM_MasterAlarm == (uint32)ECUM_ZERO) || ((EcuM_RunningTimer + time) < EcuM_MasterAlarm))
      {
        /*
         * If the current wakeup time is not updated
         * or the relative time from now is earlier than the current wakeup time,
         * shall update the wakeup time
         */

        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        /* polyspace +2 CERT-C:INT30-C [Not a defect:Low] "Overflow already checked in advance" */
        /* polyspace +1 DEFECT:UINT_OVFL [Justified:Low] "Overflow already checked in advance" */
        EcuM_AlarmTime[alarmUserInd] = EcuM_RunningTimer + time;
        EcuM_MasterAlarm             = EcuM_AlarmTime[alarmUserInd];
        EcuM_AlarmCycle              = ECUM_TRUE;
        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

        /* Set stdRetVal to E_OK */
        stdRetVal = (Std_ReturnType)E_OK;
      }
      else
      {
        /*
         * If the relative time from now is later than the current wakeup time,
         * shall not update the wakeup time and shall return ECUM_E_EARLIER_ACTIVE
         */

        /* Set stdRetVal to ECUM_E_EARLIER_ACTIVE */
        stdRetVal = (Std_ReturnType)ECUM_E_EARLIER_ACTIVE;
      }
    }
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

  /* Update return value is failed */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);
  ECUM_UNUSED(time);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_SETRELWAKEUPALARM_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_SetAbsWakeupAlarm                              **
**                                                                            **
** Service ID           : 0x23                                                **
**                                                                            **
** Description          : EcuM_SetAbsWakeupAlarm sets the user's wakeup alarm **
**                        to an absolute point in time.                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user, time                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK,                     **
**                          ECUM_E_EARLIER_ACTIVE, ECUM_E_PAST)               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_MasterAlarm,                **
**                          EcuM_AlarmTime, EcuM_RunningTimer, EcuM_AlarmCycle**
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_SearchAlarmClockUser    **
*******************************************************************************/
/* polyspace-begin CERT-C:DCL37-C [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace-begin MISRA-C3:21.2 [Not a defect:Low] "Variables define by Autosar spec R44" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_SetAbsWakeupAlarm(EcuM_UserType user, EcuM_TimeType time)
{
  /* polyspace-end MISRA-C3:21.2 CERT-C:DCL37-C */
  /* variable store return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  /*
   * Local variable for return value
   * Variable to store the array index where the user is present
   */
  uint8 alarmUserInd;
  boolean searchResult;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SETABSWAKEUPALARM_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* Check EcuM User exist or not */
    searchResult = EcuM_SearchAlarmClockUser(&alarmUserInd, user);

    /* Is reported wakeup event unknown */
    if (ECUM_FALSE == searchResult)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_SETABSWAKEUPALARM_SID, ECUM_E_INVALID_PAR);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
      if (time <= EcuM_RunningTimer)
      {
        /*
         * If the time is earlier than now,
         * shall not update the wakeup time and shall return ECUM_E_PAST
         */

        /* Set stdRetVal to ECUM_E_PAST */
        stdRetVal = (Std_ReturnType)ECUM_E_PAST;
      }
      else if ((EcuM_MasterAlarm == (uint32)ECUM_ZERO) || (time < EcuM_MasterAlarm))
      {
        /*
         * If the current wakeup time is not updated
         * or the time is earlier than the current wakeup time,
         * update the wakeup time
         */

        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        EcuM_AlarmTime[alarmUserInd] = time;
        EcuM_MasterAlarm             = EcuM_AlarmTime[alarmUserInd];
        EcuM_AlarmCycle              = ECUM_TRUE;
        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

        /* Set stdRetVal to E_OK */
        stdRetVal = (Std_ReturnType)E_OK;
      }
      else
      {
        /*
         * If the time is later than the current wakeup time,
         * shall not update the wakeup time and shall return ECUM_E_EARLIER_ACTIVE
         */

        /* Set stdRetVal to ECUM_E_EARLIER_ACTIVE */
        stdRetVal = (Std_ReturnType)ECUM_E_EARLIER_ACTIVE;
      }
    }
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

  /* Update status return value failed */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);
  ECUM_UNUSED(time);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report error to Det */
  (void)EcuM_DetReportError(ECUM_SETABSWAKEUPALARM_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_AbortWakeupAlarm                               **
**                                                                            **
** Service ID           : 0x24                                                **
**                                                                            **
** Description          : EcuM_AbortWakeupAlarm aborts the wakeup alarm       **
**                        previously set by this user.                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK, ECUM_E_NOT_ACTIVE)  **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_MasterAlarm,                **
**                          EcuM_AlarmTime                                    **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError,                              **
**                          EcuM_SearchAlarmClockUser,                        **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_AbortWakeupAlarm(EcuM_UserType user)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  /* Index to loop the number of alarms configured */
  uint8 alarmIndx;
  /* Variable to store the array index where the user is present */
  uint8 alarmUserInd;
  boolean searchResult;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    (void)EcuM_DetReportError(ECUM_ABORTWAKEUPALARM_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* To search index of a wakeup source */
    searchResult = EcuM_SearchAlarmClockUser(&alarmUserInd, user);

    /* Is reported wakeup event unknown */
    if (searchResult == ECUM_FALSE)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_ABORTWAKEUPALARM_SID, ECUM_E_INVALID_PAR);
#endif

      stdRetVal = (Std_ReturnType)ECUM_E_NOT_ACTIVE;
    }
    else
    {
      if (EcuM_MasterAlarm == EcuM_AlarmTime[alarmUserInd])
      {
        alarmIndx = (uint8)ECUM_ZERO;
        /*Abort the wakeup alarm previously set by this user*/
        /* Enter data protection  */
        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        /* Set the master alarm to max value to get the minimum alarm */
        EcuM_MasterAlarm             = ECUM_NO_ACTIVE_ALARM;
        /* Clear the validation timeout of corresponding user */
        EcuM_AlarmTime[alarmUserInd] = (uint32)ECUM_ZERO;
        /* Disable data protection */
        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

        while (alarmIndx < ECUM_NO_OF_ALARMS)
        {
          /* update again master alarm earliest set by other users*/
          /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
          if (alarmIndx != alarmUserInd)
          {
            if ((EcuM_AlarmTime[alarmIndx] != (uint32)ECUM_ZERO) && (EcuM_AlarmTime[alarmIndx] < EcuM_MasterAlarm))
            {
              /* Enter data protection  */
              SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
              /* Update the master alarm */
              EcuM_MasterAlarm = EcuM_AlarmTime[alarmIndx];
              /* Disable data protection */
              SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
            }
          }

          /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
          alarmIndx++;
        } /* end while (alarmIndx < ECUM_NO_OF_ALARMS) */
      } /* @ end if (EcuM_MasterAlarm == EcuM_AlarmTime[alarmUserInd]) */

      if (EcuM_MasterAlarm == ECUM_NO_ACTIVE_ALARM)
      {
        /*in case no alarm is set by other users, then clear the master alarm.*/
        /* Enter data protection  */
        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        /* Clear the master alarm */
        EcuM_MasterAlarm = (uint32)ECUM_ZERO;
        /* Disable data protection */
        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
      }

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    } /* @ end if (searchResult != ECUM_FALSE) */
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

  /* Update return value is failed */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  (void)EcuM_DetReportError(ECUM_ABORTWAKEUPALARM_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetCurrentTime                                 **
**                                                                            **
** Service ID           : 0x25                                                **
**                                                                            **
** Description          : EcuM_GetCurrentTime returns the current value of    **
**                        the EcuM clock                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : time                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        EcuM_InitStatus, EcuM_RunningTimer                  **
**                        Function(s) invoked    :                            **
**                        EcuM_DetReportError                                 **
*******************************************************************************/
/* polyspace-begin CERT-C:DCL37-C [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace-begin MISRA-C3:21.2 [Not a defect:Low] "Variables define by Autosar spec R44" */
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_GetCurrentTime(
    P2VAR(EcuM_TimeType, AUTOMATIC, ECUM_APPL_DATA)
        time) /* polyspace MISRA-C3:8.13 [Not a defect:Low] "The parameters pointer type  is to conform to AUTOSAR R4.4.0 spec" */
{
  /* polyspace-end MISRA-C3:21.2 CERT-C:DCL37-C */
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETCURRENTTIME_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code is for null check" */
    if (time == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETCURRENTTIME_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code is for null check" */
    else
    {
      /* Update the current running clock time */
      *time     = EcuM_RunningTimer;

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

  /* update return value is failed */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED_PTR(time);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_GETCURRENTTIME_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetWakeupTime                                  **
**                                                                            **
** Service ID           : 0x26                                                **
**                                                                            **
** Description          : EcuM_GetWakeupTime returns the current value of the **
**                        master alarm clock (the minimum absolute time of    **
**                        all user alarm clocks).                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : time                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_MasterAlarm                 **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
/* polyspace-begin CERT-C:DCL37-C [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace-begin MISRA-C3:21.2 [Not a defect:Low] "Variables define by Autosar spec R44" */
FUNC(Std_ReturnType, ECUM_CODE)
EcuM_GetWakeupTime(
    P2VAR(EcuM_TimeType, AUTOMATIC, ECUM_APPL_DATA)
        time) /* polyspace MISRA-C3:8.13 [Not a defect:Low] "The parameters pointer type  is to conform to AUTOSAR R4.4.0 spec" */
{
  /* polyspace-end CERT-C:DCL37-C MISRA-C3:21.2 */
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETWAKEUPTIME_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code is for NULL check" */
    if (time == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETWAKEUPTIME_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code is for NULL check" */
    else
    {
      if (EcuM_MasterAlarm != (uint32)ECUM_ZERO)
      {
        /* Update the alarm which is set */
        *time = EcuM_MasterAlarm;
      }
      else
      {
        /* No alarm is active or set */
        *time = ECUM_NO_ACTIVE_ALARM;
      }

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

  /* Update status return value failed */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED_PTR(time);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_GETWAKEUPTIME_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_SetClock                                       **
**                                                                            **
** Service ID           : 0x27                                                **
**                                                                            **
** Description          : EcuM_SetClock sets the EcuM clock time to the       **
**                        provided value. This API is useful for testing the  **
**                        alarm services; Alarms that take days to expire     **
**                        can be tested.                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user, time                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : Startup I must be completed.                        **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_InitStatus, EcuM_SetClockAllowedUser         **
**                          EcuM_RunningTimer                                 **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
/* polyspace-begin CERT-C:DCL37-C [Not a defect:Low] "Variables define by Autosar spec R44" */
/* polyspace-begin MISRA-C3:21.2 [Not a defect:Low] "Variables define by Autosar spec R44" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_SetClock(EcuM_UserType user, EcuM_TimeType time)
{
  /* polyspace-end MISRA-C3:21.2 CERT-C:DCL37-C */
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT) && (ECUM_ZERO != ECUM_NO_OF_CLOCKUSERS)
  uint8 i;
  boolean setClockUserFlag;

  setClockUserFlag = ECUM_FALSE;
  i                = (uint8)ECUM_ZERO;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    (void)EcuM_DetReportError(ECUM_SETCLOCK_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    while (i < ECUM_NO_OF_CLOCKUSERS)
    {
      if (user == EcuM_SetClockAllowedUser[i])
      {
        setClockUserFlag = ECUM_TRUE;
        i                = ECUM_NO_OF_CLOCKUSERS;
      }
      i++;
    }

    if (setClockUserFlag != ECUM_TRUE)
    {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      (void)EcuM_DetReportError(ECUM_SETCLOCK_SID, ECUM_E_INVALID_PAR);
#endif

      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    else
    {
      /* Enable data protection */
      SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
      /* Update the running timer */
      EcuM_RunningTimer = time;
      /* Disable data protection */
      SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }
#else /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) && (ECUM_ZERO != ECUM_NO_OF_CLOCKUSERS) */

  /* Initialize stdRetVal with E_NOT_OK */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);
  ECUM_UNUSED(time);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_SETCLOCK_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_ALARM_CLOCK_PRESENT) || (ECUM_ZERO == ECUM_NO_OF_CLOCKUSERS) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GetResetReason                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : EcuM_GetResetReason returns the current value of    **
**                        the EcuM ResetReason                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : resetreason                                         **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ResetReason, EcuM_InitStatus                 **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError                               **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GetResetReason(P2VAR(Mcu_ResetType, AUTOMATIC, ECUM_APPL_DATA) resetreason)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GETRESETREASON_SID, ECUM_E_UNINIT);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }

  /* Module is initialized */
  else
  {
    /* polyspace-begin RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    if (resetreason == NULL_PTR)
    {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_GETRESETREASON_SID, ECUM_E_PARAM_POINTER);
#endif

      /* Set stdRetVal to E_NOT_OK */
      stdRetVal = (Std_ReturnType)E_NOT_OK;
    }
    /* polyspace-end RTE:UNR [Not a defect:Low] "This part of code for NULL check" */
    else
    {
      /* Update value reset reason */
      *resetreason =
          EcuM_ResetReason; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */

      /* Set stdRetVal to E_OK */
      stdRetVal = (Std_ReturnType)E_OK;
    }
  }

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_RequestRUN                                     **
**                                                                            **
** Service ID           : 0x03                                                **
**                                                                            **
** Description          : Places a request for the RUN state. Requests can be **
**                        placed by every user made known to the state manager**
**                        at configuration time.                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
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
**                          EcuM_FlexUsers, EcuM_RunRequestStatus             **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, GetCoreID,                   **
**                          BswM_EcuM_RequestedState, BswM_RequestMode        **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_RequestRUN(EcuM_UserType user)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Initialize stdRetVal with E_NOT_OK */
  /* polyspace +1 MISRA-C3:2.2 CWE:563 [Justified:Low] "Compiler displays warning even if stdRetVal is set for all Paths" */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

#if (ECUM_MODE_HANDLING == STD_ON)

  /* Local variable for index */
  uint8 i;

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  /* flag to check the input user */
  boolean validUserRequest;
  validUserRequest = ECUM_FALSE;
#endif

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  /* Variable for check core Id */
  CoreIdType coreId;
  /* Local variable for master core result */
  coreId = GetCoreID();
#endif

  for (i = ECUM_ZERO; i < ECUM_NO_OF_USERS; i++)
  {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    if ((user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId))
#else
    if (user == EcuM_FlexUsers[i].User)
#endif
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
      validUserRequest = ECUM_TRUE;
#endif

      /* Check the duplicate request */
      SchM_Enter_EcuM_STATE_PROTECTION();
      if ((uint8)ECUM_RUNSTATUS_REQUESTED == EcuM_RunRequestStatus)
      {
        /* Set stdRetVal to E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
      else
      {
        /* set EcuM run status to ECUM_RUNSTATUS_REQUESTED */
        EcuM_RunRequestStatus = (uint8)ECUM_RUNSTATUS_REQUESTED;
        /* Set stdRetVal to E_OK */
        stdRetVal             = (Std_ReturnType)E_OK;
      }
      SchM_Exit_EcuM_STATE_PROTECTION();

      /* Request State to BswM */
      if ((Std_ReturnType)E_OK == stdRetVal)
      {
        BswM_EcuM_RequestedState(ECUM_STATE_APP_RUN, ECUM_RUNSTATUS_REQUESTED);

        /* Clear previous requests */
        BswM_RequestMode((BswM_UserType)ECUM_STATEREQ_ID, ECUM_REQUEST_RUN);
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
      {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        /* Report to DET on releasing without a matching request.*/
        (void)EcuM_DetReportError(ECUM_REQUESTRUN_SID, ECUM_E_MULTIPLE_RUN_REQUESTS);
#endif
      }

      /* Exit the loop for efficiency */
      break;
    } /* @ end if (user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId)) */
  }

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  if (ECUM_FALSE == validUserRequest)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_REQUESTRUN_SID, ECUM_E_INVALID_PAR);
  }
#endif

#else /* (ECUM_MODE_HANDLING == STD_ON) */

  /* Initialize stdRetVal with E_NOT_OK */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_REQUESTRUN_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (ECUM_MODE_HANDLING == STD_ON) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_ReleaseRUN                                     **
**                                                                            **
** Service ID           : 0x04                                                **
**                                                                            **
** Description          : Releases a RUN request previously done with a call  **
**                        to EcuM_RequestRUN. The service is intended for     **
**                        implementing AUTOSAR ports                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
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
**                          EcuM_RunRequestStatus, EcuM_FlexUsers,            **
**                          EcuM_PostRunRequestStatus,                        **
**                          EcuM_ShutdownCauseTarget                          **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, GetCoreID,                   **
**                          BswM_EcuM_RequestedState, BswM_RequestMode        **
*******************************************************************************/
/* polyspace +3 CODE-METRIC:path [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +2 CODE-METRIC:level [Justified:Low] "This function should consider the various mode" */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "This function should consider the various mode" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_ReleaseRUN(EcuM_UserType user)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Initialize stdRetVal with E_NOT_OK */
  /* polyspace +1 MISRA-C3:2.2 CWE:563 [Justified:Low] "Compiler displays warning even if stdRetVal is set for all Paths" */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

#if (ECUM_MODE_HANDLING == STD_ON)

  /* Local variable for index */
  uint8 i;

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  /* flag to check the input user */
  boolean validUserRequest;
  validUserRequest = ECUM_FALSE;
#endif

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
  /* Variable for check core Id */
  CoreIdType coreId;
  /* Local variable for master core result */
  coreId = GetCoreID();
#endif

  for (i = ECUM_ZERO; i < ECUM_NO_OF_USERS; i++)
  {
/* Check is the request user valid or not */
#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
    if ((EcuM_FlexUsers[i].User == user) && (EcuM_FlexUsers[i].CoreId == coreId))
#else
    if (EcuM_FlexUsers[i].User == user)
#endif
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
      validUserRequest = ECUM_TRUE;
#endif

      /* Check the duplicate request */
      SchM_Enter_EcuM_STATE_PROTECTION();
      if ((uint8)ECUM_RUNSTATUS_REQUESTED != EcuM_RunRequestStatus)
      {
        /* Set stdRetVal to E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
      else
      {
        /* set EcuM run status to ECUM_RUNSTATUS_RELEASED */
        EcuM_RunRequestStatus = (uint8)ECUM_RUNSTATUS_RELEASED;

        /* Set stdRetVal to E_OK */
        stdRetVal             = (Std_ReturnType)E_OK;
      }
      SchM_Exit_EcuM_STATE_PROTECTION();

      /* Request State to BswM */
      if ((Std_ReturnType)E_OK == stdRetVal)
      {
        /* Reqeust RUN and POSTRUN */
        if ((uint8)ECUM_RUNSTATUS_REQUESTED == EcuM_PostRunRequestStatus)
        {
          BswM_EcuM_RequestedState(ECUM_STATE_APP_POST_RUN, ECUM_RUNSTATUS_REQUESTED);
        }
        else
        {
          BswM_EcuM_RequestedState(ECUM_STATE_APP_POST_RUN, ECUM_RUNSTATUS_RELEASED);
        }

        BswM_EcuM_RequestedState(ECUM_STATE_APP_RUN, ECUM_RUNSTATUS_RELEASED);
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
      {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        /* Report to DET on releasing without a matching request.*/
        (void)EcuM_DetReportError(ECUM_RELEASERUN_SID, ECUM_E_MISMATCHED_RUN_RELEASE);
#endif
      }

      /* Request Mode to BswM */
      if ((uint8)ECUM_RUNSTATUS_RELEASED == EcuM_RunRequestStatus)
      {
        if ((EcuM_ShutdownTargetType)ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
        {
          /* Reqeust SLEEP when RUN state is released properly */
          if ((Std_ReturnType)E_OK == stdRetVal)
          {
            BswM_RequestMode((BswM_UserType)ECUM_STATEREQ_ID, ECUM_REQUEST_SLEEP);
          }
        }
        else if ((EcuM_ShutdownTargetType)ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
        {
          BswM_RequestMode((BswM_UserType)ECUM_STATEREQ_ID, ECUM_REQUEST_RESET);
        }
        else if ((EcuM_ShutdownTargetType)ECUM_SHUTDOWN_TARGET_OFF == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
        {
          BswM_RequestMode((BswM_UserType)ECUM_STATEREQ_ID, ECUM_REQUEST_OFF);
        }
        else
        /* polyspace +1 CWE:1071 [Justified:Low] "This part of code is intentionally left empty" */
        {
          /* Do Nothing */
        }
      }

      /* Exit the loop for efficiency */
      break;
    } /* @ end if ((user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId)) */
  }

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  if (ECUM_FALSE == validUserRequest)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_RELEASERUN_SID, ECUM_E_INVALID_PAR);
  }
#endif

#else /* (ECUM_MODE_HANDLING == STD_ON) */

  /* Initialize stdRetVal with E_NOT_OK */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  /* update return status failed */
  ECUM_UNUSED(user);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_RELEASERUN_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (ECUM_MODE_HANDLING == STD_ON) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_RequestPOST_RUN                                **
**                                                                            **
** Service ID           : 0x0a                                                **
**                                                                            **
** Description          : Places a request for the POST RUN state. Requests   **
**                        can be placed by every user made known to the state **
**                        manager at configuration time. Requests for RUN and **
**                        POST RUN must be tracked independently (in other    **
**                        words: two independent variables). The service is   **
**                        intended for implementing AUTOSAR ports.            **
**                        This API is called by SWC only. Because after all   **
**                        RUN Request is released => EcuM calls to BswM to    **
**                        request POST_RUN by BswM_EcuM_RequestedState().     **
**                        This API will never called until SWC need POST_RUN  **
**                        activity                                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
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
**                          EcuM_PostRunRequestStatus, EcuM_FlexUsers,        **
**                          EcuM_RunRequestStatus                             **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, GetCoreID,                   **
**                          BswM_EcuM_RequestedState                          **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_RequestPOST_RUN(EcuM_UserType user)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Initialize stdRetVal with E_NOT_OK */
  /* polyspace +1 MISRA-C3:2.2 CWE:563 [Justified:Low] "Compiler displays warning even if stdRetVal is set for all Paths" */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

#if (ECUM_MODE_HANDLING == STD_ON)

  /* Local variable for index */
  uint8 i;

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  /* flag to check the input user */
  boolean validUserRequest;
  validUserRequest = ECUM_FALSE;
#endif

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* Variable for check core Id */
  CoreIdType coreId;
  /* Local variable for master core result */
  coreId = GetCoreID();
#endif

  for (i = ECUM_ZERO; i < ECUM_NO_OF_USERS; i++)
  {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    if ((user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId))
#else
    if (user == EcuM_FlexUsers[i].User)
#endif
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
      validUserRequest = ECUM_TRUE;
#endif

      /* Check the duplicate request */
      SchM_Enter_EcuM_STATE_PROTECTION();
      if ((uint8)ECUM_RUNSTATUS_REQUESTED == EcuM_PostRunRequestStatus)
      {
        /* Set stdRetVal to E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
      else
      {
        /* set EcuM run status to ECUM_RUNSTATUS_REQUESTED */
        EcuM_PostRunRequestStatus = (uint8)ECUM_RUNSTATUS_REQUESTED;
        /* Set stdRetVal to E_OK */
        stdRetVal                 = (Std_ReturnType)E_OK;
      }
      SchM_Exit_EcuM_STATE_PROTECTION();

      /* Request State to BswM */
      if ((Std_ReturnType)E_OK == stdRetVal)
      {
        if ((uint8)ECUM_RUNSTATUS_REQUESTED == EcuM_RunRequestStatus)
        /* polyspace +1 CWE:1071 [Justified:Low] "This part of code is intentionally left empty" */
        {
          /* BswM_EcuM_RequestedState() will be invoked in EcuM_ReleaseRUN() */
        }
        else
        {
          BswM_EcuM_RequestedState(ECUM_STATE_APP_POST_RUN, ECUM_RUNSTATUS_REQUESTED);
        }
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
      {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        /* Report to DET on releasing without a matching request.*/
        (void)EcuM_DetReportError(ECUM_REQUESTPOST_RUN_SID, ECUM_E_MULTIPLE_RUN_REQUESTS);
#endif
      }

      /* Exit the loop for efficiency */
      break;
    } /* @ end if (user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId)) */
  }

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  if (ECUM_FALSE == validUserRequest)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_REQUESTPOST_RUN_SID, ECUM_E_INVALID_PAR);
  }
#endif

#else /* (ECUM_MODE_HANDLING == STD_ON) */

  /* Initialize stdRetVal with E_NOT_OK */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  ECUM_UNUSED(user);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_REQUESTPOST_RUN_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (ECUM_MODE_HANDLING == STD_ON) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_ReleasePOST_RUN                                **
**                                                                            **
** Service ID           : 0x0b                                                **
**                                                                            **
** Description          : Releases a RUN request previously done with a call  **
**                        to EcuM_RequestRUN. The service is intended for     **
**                        implementing AUTOSAR ports.                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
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
**                          EcuM_PostRunRequestStatus, EcuM_FlexUsers         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, GetCoreID,                   **
**                          BswM_EcuM_RequestedState                          **
*******************************************************************************/
FUNC(Std_ReturnType, ECUM_CODE) EcuM_ReleasePOST_RUN(EcuM_UserType user)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Initialize stdRetVal with E_NOT_OK */
  /* polyspace +1 MISRA-C3:2.2 CWE:563 [Justified:Low] "Compiler displays warning even if stdRetVal is set for all Paths" */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

#if (ECUM_MODE_HANDLING == STD_ON)

  /* Local variable for index */
  uint8 i;

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  /* flag to check the input user */
  boolean validUserRequest;
  validUserRequest = ECUM_FALSE;
#endif

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* Variable for check core Id */
  CoreIdType coreId;
  /* Local variable for master core result */
  coreId = GetCoreID();
#endif

  for (i = ECUM_ZERO; i < ECUM_NO_OF_USERS; i++)
  {
/* Check is the request user valid or not */
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
    if ((user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId))
#else
    if (user == EcuM_FlexUsers[i].User)
#endif
    {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
      validUserRequest = ECUM_TRUE;
#endif

      /* Check the duplicate request */
      SchM_Enter_EcuM_STATE_PROTECTION();
      if ((uint8)ECUM_RUNSTATUS_REQUESTED != EcuM_PostRunRequestStatus)
      {
        /* Set stdRetVal to E_NOT_OK */
        stdRetVal = (Std_ReturnType)E_NOT_OK;
      }
      else
      {
        /* set EcuM run status to ECUM_RUNSTATUS_RELEASED */
        EcuM_PostRunRequestStatus = (uint8)ECUM_RUNSTATUS_RELEASED;
        /* Set stdRetVal to E_OK */
        stdRetVal                 = (Std_ReturnType)E_OK;
      }
      SchM_Exit_EcuM_STATE_PROTECTION();

      /* Request State to BswM */
      if ((Std_ReturnType)E_OK == stdRetVal)
      {
        BswM_EcuM_RequestedState(ECUM_STATE_APP_POST_RUN, ECUM_RUNSTATUS_RELEASED);
      }
      else
      /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
      {
#if (ECUM_DEV_ERROR_DETECT == STD_ON)
        /* Report to DET on releasing without a matching request.*/
        (void)EcuM_DetReportError(ECUM_RELEASEPOST_RUN_SID, ECUM_E_MISMATCHED_RUN_RELEASE);
#endif
      }

      /* Exit the loop for efficiency */
      break;
    } /* @ end if ((user == EcuM_FlexUsers[i].User) && (coreId == EcuM_FlexUsers[i].CoreId)) */
  }

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
  if (ECUM_FALSE == validUserRequest)
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_RELEASEPOST_RUN_SID, ECUM_E_INVALID_PAR);
  }
#endif

#else /* (STD_ON == ECUM_MODE_HANDLING) */

  /* Initialize stdRetVal with E_NOT_OK */
  stdRetVal = (Std_ReturnType)E_NOT_OK;

  /* update return status failed */
  ECUM_UNUSED(user);

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  /* Report to DET */
  (void)EcuM_DetReportError(ECUM_RELEASEPOST_RUN_SID, ECUM_E_SERVICE_DISABLED);
#endif

#endif /* (STD_ON != ECUM_MODE_HANDLING) */

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_SetState                                       **
**                                                                            **
** Service ID           : 0x2b                                                **
**                                                                            **
** Description          : Function called by BswM to notify about             **
**                        State Switch.                                       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : state                                               **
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
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, BswM_EcuM_CurrentState       **
**                          Rte_Switch_EcuM_currentMode_currentMode           **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_SetState(EcuM_ShutdownTargetType state)
{
  if ((state != ECUM_STATE_APP_POST_RUN) && (state != ECUM_STATE_APP_RUN) && (state != ECUM_STATE_SHUTDOWN) &&
      (state != ECUM_STATE_SLEEP) && (state != ECUM_STATE_STARTUP))
  /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SETSTATE_SID, ECUM_E_STATE_PAR_OUT_OF_RANGE);
#endif
  }
  else
  {
    /* Set state */
    EcuM_State = state;

    /* Indicate the corresponding mode to the RTE */
    (void)Rte_Switch_currentMode_currentMode(state);

    /* Indicate the corresponding mode to the BswM */
    BswM_EcuM_CurrentState(state);
  }
}

/*******************************************************************************
** Function Name        : EcuM_SetWakeupEvent                                 **
**                                                                            **
** Service ID           : 0x0C                                                **
**                                                                            **
** Description          : This routine is responsible for setting up off      **
**                        wakeup event. It takes the value and stores in the  **
**                        internal variable. This function must start the     **
**                        wakeup validation timeout timer.                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant, Non-Interruptible                    **
**                                                                            **
** Input Parameters     : sources                                             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)    :                             **
**                          EcuM_WakeupType, EcuM_AlarmCycle,                 **
**                          EcuM_RunningTimer, EcuM_MasterAlarm,              **
**                          EcuM_SleepCycle, EcuM_AlarmExpired,               **
**                          EcuM_WakeupSource, EcuM_WakeupCounter,            **
**                          EcuM_WakeupStatus, EcuM_PendingWakeupEvents,      **
**                          EcuM_ValidatedWakeupEvents, EcuM_NextTick         **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, ComM_EcuM_WakeUpIndication,  **
**                          BswM_EcuM_CurrentWakeup, EcuM_EndCheckWakeup      **
**                          EcuM_SearchSleepModeWakeupSource                  **
*******************************************************************************/
/* polyspace +3 CODE-METRIC:calls [Not a defect:Low] "This is a standard function for a specific feature" */
/* polyspace +2 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "This function should consider the conditions defined in the specification" */
FUNC(void, ECUM_CODE) EcuM_SetWakeupEvent(EcuM_WakeupSourceType sources)
{
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  boolean alarmExpired;
#endif
  uint8 sourceIndex;
  boolean searchResult;

  sourceIndex = (uint8)ECUM_ZERO;
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  alarmExpired = FALSE;
#endif

  /* Is module not initialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_SETWAKEUPEVENT_SID, ECUM_E_UNINIT);
#endif
  }

  /* Module is initialized */
  else
  {
    searchResult = EcuM_SearchSleepModeWakeupSource(&sourceIndex, sources);

    /* Is the reported event is an unknown event */
    if (searchResult == FALSE)
    {
      SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
      EcuM_WakeupType = ECUM_WK_UNKNOWN;
      SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_SETWAKEUPEVENT_SID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
#endif
    }
    /* For Valid Wakeup event */
    else
    {
      /*
       * If EcuM_SetWakeupEvent is called for the corresponding
       * wakeup source the CheckWakeupTimer is cancelled
       */

      EcuM_EndCheckWakeup(sources);

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
      /*
       * When alarm is present and
       * the source is a alarm source or normal source
       */
      if (sources == ECUM_ALARM_WAKEUP_SOURCE_ID)
      {
        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        /* Update wakeup type value */
        EcuM_WakeupType = ECUM_WK_KNOWN_ALARM;
        /* Update alarm cycle */
        EcuM_AlarmCycle = TRUE;
        /* Update wakeup counter */
        /* polyspace +2 CERT-C:INT30-C [Justified:Low] "EcuM_WakeupCounterTime cannot overflow as it is reset to zero once it reaches ECUM_WAKEUP_PERIOD, which is within the range of uint32." */
        /* polyspace +1 DEFECT:UINT_OVFL [Justified:Low] "EcuM_WakeupCounterTime cannot overflow as it is reset to zero once it reaches ECUM_WAKEUP_PERIOD, which is within the range of uint32." */
        EcuM_WakeupCounterTime++;

        if (EcuM_WakeupCounterTime == ECUM_WAKEUP_PERIOD)
        {
          /* Update running timer */
          /* polyspace +2 CERT-C:INT30-C [Justified:Low] "EcuM_RunningTimer will not overflow because the system is expected to be restarted or powered off before reaching the maximum uint32 value." */
          /* polyspace +1 DEFECT:UINT_OVFL [Justified:Low] "EcuM_RunningTimer will not overflow because the system is expected to be restarted or powered off before reaching the maximum uint32 value." */
          EcuM_RunningTimer++;
          /* Clear wakeup counter */
          EcuM_WakeupCounterTime = (uint32)ECUM_ZERO;
        }

        if ((EcuM_RunningTimer >= EcuM_MasterAlarm) && (EcuM_MasterAlarm != (uint32)ECUM_ZERO))
        {
          EcuM_AlarmExpired = TRUE;
          /* set flag alarm timer is expired */
          alarmExpired      = TRUE;
          /* Clear master alarm */
          EcuM_MasterAlarm  = (uint32)ECUM_ZERO;
        }

        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
      }
      else
      {
        SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
        EcuM_WakeupType   = ECUM_WK_KNOWN;
        EcuM_SleepCycle   = FALSE;
        EcuM_AlarmExpired = TRUE;
        SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

        alarmExpired = TRUE;
      }

      if (TRUE == alarmExpired)
#endif /* (ECUM_ALARM_CLOCK_PRESENT == STD_ON) */
      {
        /* Is validation required */
        /* polyspace-begin RTE:UNR [Not a defect:Low] "WakeupValidationTimeOut changed by user configuration" */
        /* polyspace +1 RTE:OBAI [Not a defect :Low] "Index has been checked" */
        if (EcuM_WakeupSource[sourceIndex].WakeupValidationTimeOut != (uint16)ECUM_ZERO)
        {
          /* Is validation count zero */
          if (EcuM_WakeupCounter[sourceIndex] == (uint16)ECUM_ZERO)
          {
            if (EcuM_WakeupStatus[sourceIndex] != ECUM_WKSTATUS_PENDING)
            {
              /* To enable data protection */
              SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

              /* Update WakeupCounter with configured WakeupValidationCount */
              EcuM_WakeupCounter[sourceIndex] = EcuM_WakeupSource[sourceIndex].WakeupValidationTimeOut /
                                                ((uint16)(ECUM_MAIN_FUNCTION_PERIOD * ECUM_CONVERT_S_TO_MS));

              /* Update Status of wakeup source as PENDING */
              EcuM_WakeupStatus[sourceIndex] = ECUM_WKSTATUS_PENDING;

              /* Update the pending wakeup events variable */
              EcuM_PendingWakeupEvents |= sources;

              /* To disable data protection */
              SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

              /* Indicate current status of Wakeup source to BswM */
              BswM_EcuM_CurrentWakeup(EcuM_WakeupSource[sourceIndex].WakeupSourceId, ECUM_WKSTATUS_PENDING);
            } /* @ end if (EcuM_WakeupStatus[sourceIndex] != ECUM_WKSTATUS_PENDING) */
          } /* @ end if (EcuM_WakeupCounter[sourceIndex] == (uint16)ECUM_ZERO) */
        } /* @ end if (EcuM_WakeupSource[sourceIndex].WakeupValidationTimeOut != ECUM_ZERO) */
        /* polyspace-end RTE:UNR [Not a defect:Low] "WakeupValidationTimeOut changed by user configuration" */

        /* Validation Not Required */
        else
        {
          /* polyspace +1 RTE:OBAI [Not a defect:Low] "Index has been checked" */
          if (EcuM_WakeupStatus[sourceIndex] != ECUM_WKSTATUS_VALIDATED)
          {
            /* To enable data protection */
            SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

            /* Update Status of wakeup source as VALIDATED */
            EcuM_WakeupStatus[sourceIndex] = ECUM_WKSTATUS_VALIDATED;

            /* Update the Validated event variable with sources */
            EcuM_ValidatedWakeupEvents |= sources;

            /* To disable data protection */
            SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

            /* Indicate current status of Wakeup source to BswM */
            BswM_EcuM_CurrentWakeup(EcuM_WakeupSource[sourceIndex].WakeupSourceId, ECUM_WKSTATUS_VALIDATED);

            /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
            if (EcuM_WakeupSource[sourceIndex].ComMChannel != ECUM_COMM_INVALID_CHANNEL)
            {
              /* Indicate the wakeup event to ComM */
              ComM_EcuM_WakeUpIndication((NetworkHandleType)(EcuM_WakeupSource[sourceIndex].ComMChannel));
            }
            /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
          }
        } /* @ end if (EcuM_WakeupSource[sourceIndex].WakeupValidationTimeOut == (uint16)ECUM_ZERO) */
      } /* @ end if (TRUE == alarmExpired) */
    } /* @ end if (searchResult != FALSE) */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */
}

/*******************************************************************************
** Function Name        : EcuM_ValidateWakeupEvent                            **
**                                                                            **
** Service ID           : 0x14                                                **
**                                                                            **
** Description          : EcuM_ValidateWakeupEvent() routine is responsible   **
**                        for validating all the WAKEUP events The validation **
**                        shall be valid when ANDing the parameter events with**
**                        the internal variable of pending wakeup events      **
**                        results in a value other than null.The service shall**
**                        invoke ComM_EcuM_WakeUpIndication of the            **
**                        Communication Manager for each event in the         **
**                        parameter, which is listed in the                   **
**                        ECUM_WKSOURCE_COMIF_XREF_LIST                       **
**                        configuration parameter.                            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : sources                                             **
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
**                          EcuM_InitStatus, EcuM_PendingWakeupEvents         **
**                          EcuM_State, EcuM_WakeupSource, EcuM_WakeupStatus  **
**                          EcuM_WakeupCounter, EcuM_ValidatedWakeupEvents    **
**                          EcuM_WakeupPncIndex                               **
**                        Function(s) invoked    :                            **
**                          EcuM_DetReportError, EcuM_SearchWakeupSource,     **
**                          ComM_EcuM_WakeUpIndication,                       **
**                          BswM_EcuM_CurrentWakeup                           **
**                          ComM_EcuM_PNCWakeUpIndication                     **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
FUNC(void, ECUM_CODE) EcuM_ValidateWakeupEvent(EcuM_WakeupSourceType sources)
{
  /* The variable index is used as index for WakeupSource structure array */
  uint8 sourceIndex;
#if (ECUM_COMM_PNC_SUPPORT == STD_ON)
  /* Index value for check cluster request source */
  uint8 comMPncIndex;
#endif

  /* The boolean variable checks whether the search result is TRUE or FALSE */
  boolean searchResult;

  /* Is module uninitialized */
  if (ECUM_UNINITIALIZED == EcuM_InitStatus)
  /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
  {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    (void)EcuM_DetReportError(ECUM_VALIDATEWAKEUPEVENT_SID, ECUM_E_UNINIT);
#endif
  }

  /* Module is initialized */
  else
  {
    /* Get wakeup source exist or not */
    searchResult = EcuM_SearchWakeupSource(&sourceIndex, sources);

    /* Is Wakeup Source unknown */
    if (FALSE == searchResult)
    /* polyspace +1 CWE:1071 [Justified:Low] "Implemented code by configuration change" */
    {
/* Report to DET */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
      (void)EcuM_DetReportError(ECUM_VALIDATEWAKEUPEVENT_SID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);
#endif
    }

    /* Known wakeup source */
    else
    {
      /* Is WakeupStatus of wakeup source(s) PENDING */
      if ((EcuM_PendingWakeupEvents & sources) != (EcuM_WakeupSourceType)ECUM_ZERO)
      {
        /* polyspace-begin RTE:OBAI [Not a defect:Low] "index is checked manual and it is not outside" */
        /* Is wakeup source a communication channel OR LblValidateFlag set */
        if ((EcuM_State != ECUM_STATE_STARTUP_TWO) ||
            (EcuM_WakeupSource[sourceIndex].ComMChannel != ECUM_COMM_INVALID_CHANNEL))
        {
          if (EcuM_WakeupStatus[sourceIndex] != ECUM_WKSTATUS_VALIDATED)
          {
            /* To enable data protection */
            SchM_Enter_EcuM_WAKEUP_STATUS_PROTECTION();

            /* Update Status of wakeup source as VALIDATED */
            EcuM_WakeupStatus[sourceIndex]  = ECUM_WKSTATUS_VALIDATED;

            /* Clear Validation Timeout Counter */
            EcuM_WakeupCounter[sourceIndex] = (uint16)ECUM_ZERO;

            /* Update the Validated event variable with sources */
            EcuM_ValidatedWakeupEvents |= sources;

            /* Clear wakeup event from pending list */
            EcuM_PendingWakeupEvents &= (EcuM_WakeupSourceType)(~sources);

            /* To disable data protection */
            SchM_Exit_EcuM_WAKEUP_STATUS_PROTECTION();

            /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
            if (EcuM_WakeupSource[sourceIndex].ComMChannel != ECUM_COMM_INVALID_CHANNEL)
            {
              /* Indicate the wakeup event to ComM */
              /* polyspace +3 CERT-C:INT31-C [Justified:Low] "ComMChannel cannot be overflowed as align to range constraint in configuration" */
              /* polyspace +2 DEFECT:UINT_CONV_OVFL [Justified:Low] "ComMChannel cannot be overflowed as align to range constraint in configuration" */
              ComM_EcuM_WakeUpIndication((NetworkHandleType)(EcuM_WakeupSource[sourceIndex].ComMChannel));
            }
/* polyspace-end RTE:UNR */

/* EcuM_ValidateWakeupEvent shall invoke ComM_EcuM_PNCWakeUpIndication */
#if (ECUM_COMM_PNC_SUPPORT == STD_ON)
            if (EcuM_WakeupSource[sourceIndex].ptrComMPNCGroup != NULL_PTR)
            {
              /* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Reachable code by configuration change" */
              /* polyspace-begin MISRA-C3:2.1 [Justified:Medium] "Reachable code by configuration change" */
              /* polyspace-begin MISRA-C3:14.3 [Justified:Medium] "Reachable code by configuration change" */
              /* polyspace-begin RTE:IDP [Not a defect:Low] "the index of ptrComMPNCGroup is limited by the number of PnC using in each wakeupsource" */
              /* Indicate the wakeup event to ComMPNC */
              for (comMPncIndex = (uint8)ECUM_ZERO; comMPncIndex < EcuM_WakeupPncIndex[sourceIndex]; comMPncIndex++)
              {
                /* polyspace-begin MISRA-C3:18.1 [Not a defect:Low] "The code ensures that any pointer arithmetic performed is within the bounds of the array." */
                ComM_EcuM_PNCWakeUpIndication(
                    (PNCHandleType)(EcuM_WakeupSource[sourceIndex].ptrComMPNCGroup[comMPncIndex]));
                /* polyspace-end MISRA-C3:18.1 [Not a defect:Low] "The code ensures that any pointer arithmetic performed is within the bounds of the array." */
              }
              /* polyspace-end DEFECT:DEAD_CODE */
              /* polyspace-end MISRA-C3:2.1 */
              /* polyspace-end MISRA-C3:14.3 */
              /* polyspace-end RTE:IDP [Not a defect:Low] */
            }
#endif /* (ECUM_COMM_PNC_SUPPORT == STD_ON) */

            /* Indicate current status of Wakeup source to BswM */
            BswM_EcuM_CurrentWakeup(EcuM_WakeupSource[sourceIndex].WakeupSourceId, ECUM_WKSTATUS_VALIDATED);
          }
        } /*
           * end if ((EcuM_State != ECUM_STATE_STARTUP_TWO) ||
           * (EcuM_WakeupSource[sourceIndex].ComMChannel !=
           * ECUM_COMM_INVALID_CHANNEL))
           */
        /* polyspace-end RTE:OBAI [Not a defect:Low] "index is checked manual and it is not outside" */
      } /* @ end if ((EcuM_PendingWakeupEvents & sources) != ECUM_ZERO) */
    } /* @ end if (FALSE != searchResult) */
  } /* @ end if (ECUM_UNINITIALIZED != EcuM_InitStatus) */
}

/*******************************************************************************
** Function Name        : EcuM_IsMasterCore                                   **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Returns whether the current core is Master or not   **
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
** Return parameter     : boolean (TRUE - Master Core, FALSE - Slave Core)    **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_CoreID                                       **
**                        Function(s) invoked    :                            **
**                          GetCoreID()                                       **
*******************************************************************************/
FUNC(boolean, ECUM_CODE) EcuM_IsMasterCore(void)
{
  boolean isMasterCore;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  CoreIdType coreId;

  /* Get the core id of currently running core */
  coreId = GetCoreID();

  /* polyspace-begin DEFECT:DEAD_CODE [Justified:Medium] "Reachable code by configuration change" */
  /* polyspace-begin MISRA-C3:2.1 [Justified:Medium] "Reachable code by configuration change" */
  /* polyspace-begin MISRA-C3:14.3 [Justified:Medium] "Reachable code by configuration change" */
  /*
   * Array for Core ID
   * Master Core : EcuM_CoreID[0]
   * Slave Cores : EcuM_CoreID[1] ~
   */
  if (OS_CORE_ID_MASTER == coreId)
  {
    isMasterCore = TRUE;
  }
  else
  {
    isMasterCore = FALSE;
  }
/* polyspace-end DEFECT:DEAD_CODE */
/* polyspace-end MISRA-C3:2.1 */
/* polyspace-end MISRA-C3:14.3 */
#else
  isMasterCore = TRUE;
#endif

  return isMasterCore;
}

#define ECUM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

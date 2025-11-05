/* polyspace:begin<MISRA-C3:1.1:Not a defect:Justify with annotations> The number of macros doesn't matter. */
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
**  SRC-MODULE: OsImp.c                                                       **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Provision of external APIs                                    **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: yes                                       **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 1.1.0     30-Apr-2025    YE.Lee        CP44STD-3748, CP44STD-4169          **
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp.h"
#include "OsImp_Debug.h"
#include "OsImp_Hook.h"
#include "OsImp_Arch_EccConfig.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/* polyspace-begin DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */
#define OSIMP_START_SEC_VAR_CLEARED_16
#include "MemMap.h"
/** This global variable used to save position of logs */
VAR(uint16, OSIMP_VAR) OsImp_GusLogPos[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_16
#include "MemMap.h"
/* polyspace-end DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */

#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
/** This global variable used to save logs */
VAR(OsImp_LogValueType, OSIMP_VAR) OsImp_GulLog[OSIMP_CORE_COUNT][OSIMP_LOG_MAX];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"


/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/

#define OSIMP_START_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
** Function Name      : OsImp_Init                                            **
**                                                                            **
** Service ID         : NA                                                    **
**                                                                            **
** Description        : Set ECC configuration for handling ECC error          **
**                                                                            **
** Sync/Async         : Synchronous                                           **
**                                                                            **
** Re-entrancy        : Non Reentrant                                         **
**                                                                            **
** Input Parameters   : None                                                  **
**                                                                            **
** InOut parameter    : None                                                  **
**                                                                            **
** Output Parameters  : None                                                  **
**                                                                            **
** Return parameter   : void                                                  **
**                                                                            **
** Preconditions      : None                                                  **
**                                                                            **
** Remarks            : Global Variable(s) : None                             **
**                                                                            **
**                      Function(s) invoked :                                 **
**                      OsImp_ClearEccStatus(), OsImp_SetEccConfig()          **
*******************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_Init(void)
{
  /* clear ECC Error flag in ECM */
  OsImp_ClearEccStatus();
  /* set ECC register for RAM and PFLASH */
  OsImp_SetEccConfig();

  /* clear log */
  for(uint16 LulCoreId = 0; LulCoreId < OSIMP_CORE_COUNT; LulCoreId++)
  {
    OsImp_GusLogPos[LulCoreId] = OSIMP_ZERO;
    for(uint16 LulLogIdx = 0; LulLogIdx < OSIMP_LOG_MAX; LulLogIdx++)
    {
      OsImp_GulLog[LulCoreId][LulLogIdx] = OSIMP_LOG_NONE;
    }
  }
}

/*********************************************************************************************
 ** Function Name        : OsImp_UserGetCPULoad                                             **       
 **                                                                                         **       
 ** Service ID           : NA                                                               **       
 **                                                                                         **       
 ** Description          : This service is used to get CPU and Interrupt Load.              **       
 **                                                                                         **       
 ** Sync/Async           : Synchronous                                                      **       
 **                                                                                         **       
 ** Re-entrancy          : None Re-entrant                                                  **       
 **                                                                                         **       
 ** Input Parameters     : restart    OSIMP_TRUE : Get load and restart measurement         **       
 **                                   OSIMP_FALSE : Just get load                           **       
 ** InOut Parameter      : LpLoad     A pointer for save CPU and IT load                    **       
 **                                                                                         **       
 ** Output Parameters    : None                                                             **       
 **                                                                                         **       
 ** Return parameter     : void                                                             **       
 **                                                                                         **       
 ** Preconditions        : NA                                                               **       
 **                                                                                         **       
 ** Remarks              : Global Variable(s)     :                                         **       
 **                        OsImp_GusCPULoad, OsImp_GusCPULoadPeak, OsImp_GusCPULoadMean,    **       
 **                        OsImp_GusITLoad, OsImp_GusITLoadPeak, OsImp_GusITLoadMean        **       
 **                                                                                         **       
 **                        Function(s) invoked    :                                         **       
 **                        OS_DISABLE_AND_SAVE_INTERRUPTS(), OsImp_MeasureCPULoad(),        **       
 **                        OS_RESTORE_INTERRUPTS()                                          **       
 ********************************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
FUNC(void, OSIMP_CODE) OsImp_UserGetCPULoad(
                  CONSTP2VAR(OsImp_LoadType, AUTOMATIC, OSIMP_VAR) LpLoad, boolean restart)
{
  #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
  uint32 LulIntStat;
  #endif
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
  LulIntStat = OS_DISABLE_AND_SAVE_INTERRUPTS();
  #endif 
  
  if (restart == OSIMP_TRUE)
  {
    OsImp_MeasureCPULoad();
  }

  /* polyspace<RTE: UNR : Not a defect : No Action Planned > NULL pointer check */
  if (LpLoad != NULL_PTR)
  {
	/* polyspace:begin<MISRA-C3:D4.14:Not a defect:Justify with annotations> Already checked wheter it is NULL or not */
    LpLoad->usCPULoad = OsImp_GusCPULoad[OS_CORE_ID];
    /* polyspace:end<MISRA-C3:D4.14:Not a defect:Justify with annotations> index is valid and verified manually */
    LpLoad->usCPULoadPeak = OsImp_GusCPULoadPeak[OS_CORE_ID];
    LpLoad->usCPULoadMean = OsImp_GusCPULoadMean[OS_CORE_ID];    
    LpLoad->usITLoad = OsImp_GusITLoad[OS_CORE_ID];
    LpLoad->usITLoadPeak = OsImp_GusITLoadPeak[OS_CORE_ID];
    LpLoad->usITLoadMean = OsImp_GusITLoadMean[OS_CORE_ID];
	/* polyspace:end<MISRA-C3:D4.14> */
  }

  #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
  /* polyspace:begin<MISRA-C3:10.3:Not a defect:Justify with annotations> type casting does not affect the result */
  OS_RESTORE_INTERRUPTS(LulIntStat);
  /* polyspace:end<MISRA-C3:10.3> */
  #endif
}
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

/******************************************************************************
 ** Function Name        : OsImp_ClearCPULoadPeak                            **      
 **                                                                          **      
 ** Service ID           : NA                                                **      
 **                                                                          **      
 ** Description          : Clear CPU Load Peak value in current core.        **      
 **                                                                          **      
 ** Sync/Async           : Synchronous                                       **      
 **                                                                          **      
 ** Re-entrancy          : Re-entrant                                        **      
 **                                                                          **      
 ** Input Parameters     : None                                              **      
 **                                                                          **      
 ** InOut Parameters     : None                                              **      
 **                                                                          **      
 ** Output Parameters    : None                                              **      
 **                                                                          **      
 ** Return parameter     : Void                                              **      
 **                                                                          **      
 ** Preconditions        : NA                                                **      
 **                                                                          **      
 ** Remarks              : Global Variable(s)     :                          **      
 **                        OsImp_GusCPULoadPeak                              **      
 **                                                                          **      
 **                        Function(s) invoked    :                          **      
 **                        None                                              **      
 *****************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
FUNC(void, OSIMP_CODE) OsImp_ClearCPULoadPeak(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* polyspace:begin<MISRA-C3:D4.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* polyspace:begin<MISRA-C3:18.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  OsImp_GusCPULoadPeak[OS_CORE_ID] = OSIMP_ZERO;
  /* polyspace:end<MISRA-C3:D4.1> */
  /* polyspace:end<MISRA-C3:18.1> */
}
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

/**********************************************************************************
 ** Function Name        : OsImp_ClearITLoadPeak                                 **
 **                                                                              **
 ** Service ID           : NA                                                    **
 **                                                                              **
 ** Description          : Clear Interrupt Load Peak value in current core.      **
 **                                                                              **
 ** Sync/Async           : Synchronous                                           **
 **                                                                              **
 ** Re-entrancy          : Re-entrant                                            **
 **                                                                              **
 ** Input Parameters     : None                                                  **
 **                                                                              **
 ** InOut Parameters     : None                                                  **
 **                                                                              **
 ** Output Parameters    : None                                                  **
 **                                                                              **
 ** Return parameter     : Void                                                  **
 **                                                                              **
 ** Preconditions        : NA                                                    **
 **                                                                              **
 ** Remarks              : Global Variable(s)     :                              **
 **                        OsImp_GusITLoadPeak                                   **
 **                                                                              **
 **                        Function(s) invoked    :                              **
 **                        None                                                  **
 *********************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
FUNC(void, OSIMP_CODE) OsImp_ClearITLoadPeak(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* polyspace:begin<MISRA-C3:D4.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* polyspace:begin<MISRA-C3:18.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  OsImp_GusITLoadPeak[OS_CORE_ID] = OSIMP_ZERO;
  /* polyspace:end<MISRA-C3:D4.1> */
  /* polyspace:end<MISRA-C3:18.1> */
}
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */

/*********************************************************************************
 ** Function Name        : OsImp_RestartMeanLoad                                **    
 **                                                                             **    
 ** Service ID           : NA                                                   **    
 **                                                                             **    
 ** Description          : This service is used to restart the measure of       **    
 **                        the mean of CPU/IT load.                             **    
 **                                                                             **    
 ** Sync/Async           : Synchronous                                          **    
 **                                                                             **    
 ** Re-entrancy          : Non Re-entrant                                       **    
 **                                                                             **    
 ** Input Parameters     : None                                                 **    
 **                                                                             **    
 ** InOut Parameters     : None                                                 **    
 **                                                                             **    
 ** Output Parameters    : None                                                 **    
 **                                                                             **    
 ** Return parameter     : Void                                                 **    
 **                                                                             **    
 ** Preconditions        : NA                                                   **    
 **                                                                             **    
 ** Remarks              : Global Variable(s)     :                             **    
 **                        OsImp_GulMeasureCount, OsImp_GullITLoadSum           **
 **                        OsImp_GullCPULoadSum                                 **    
 **                                                                             **    
 **                        Function(s) invoked    :                             **    
 **                        None                                                 **    
 *********************************************************************************/
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
FUNC(void, OSIMP_CODE) OsImp_RestartMeanLoad(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace:begin<MISRA-C3:D4.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* polyspace<MISRA-C3:18.1:Not a defect:Justify with annotations> pre-defined index is used */
  OsImp_GulMeasureCount[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GullITLoadSum[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GullCPULoadSum[OS_CORE_ID] = OSIMP_ZERO;
  /* polyspace:end<MISRA-C3:D4.1> */
}
#endif /* if (OSIMP_DEBUG_CPULOAD == STD_ON) */

/*********************************************************************************************
 **  Function Name       : OsImp_GetMaxStackUsage                                           **
 **                                                                                         **
 ** Service ID           : NA                                                               **
 **                                                                                         **
 ** Description          : This service is used to get max stack usage of the               **
 **                        stack which is used by the target Task.                          **
 **                                                                                         **
 ** Sync/Async           : Synchronous                                                      **
 **                                                                                         **
 ** Re-entrancy          : None Re-entrant                                                  **
 **                                                                                         **
 ** Input Parameters     : LddTaskId    Task ID                                             **
 **                                                                                         **
 ** InOut Parameters     : pStackUsage  Stack usage of the stack which is used by           **
 **                                     Task                                                **
 **                      : pStackSize  Total stack size of the stack which is               **
 **                                     used by TaskD                                       **
 ** Output Parameters    : None                                                             **
 **                                                                                         **
 **                                                                                         **
 ** Return parameter     : StatusType   E_OK          no error                              **
 **                                     E_NOT_OK      error occurs during execution         **
 **                                                                                         **
 ** Preconditions        : NA                                                               **
 **                                                                                         **
 ** Remarks              : Global Variable(s)     :                                         **
 **                        Os_GaaStaticTask, Os_GaaStack                                    **
 **                                                                                         **
 **                        Function(s) invoked    :                                         **
 **                        None                                                             **
 ********************************************************************************************/
#if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
FUNC(StatusType, OSIMP_CODE) OsImp_GetMaxStackUsage(TaskType LddTaskId, uint32* pStackUsage, uint32* pStackSize)
{
  StatusType LddStatusReturn;
  Os_StackType* pStackArea;
  uint32 LulStackUsage;
  uint32 LulStackEmpty;
  uint16 LusStackSize;
  uint16 LusIdx;
  uint16 LusPos;
  
  LddStatusReturn = E_OS_STATE;
  /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "With each value of OS_CAT2_ISR_COUNT base on config for each TCs, so It isn't dead code with value 0" */
  if ((LddTaskId < (OS_TASK_COUNT + OS_CAT2_ISR_COUNT + OS_CORE_COUNT)) &&
      (pStackUsage != NULL_PTR) && (pStackSize != NULL_PTR))
   /* polyspace-end MISRA-C3:2.2 [Justified:Low] "With each value of OS_CAT2_ISR_COUNT base on config for each TCs, so It isn't dead code with value 0" */
  {
    /* 255 means invalid stack index */
    LusIdx = Os_GaaStaticTask[LddTaskId].ucStackIndex;
    if(LusIdx != 255)
    {
      pStackArea = Os_GaaStack[LusIdx].pStackArea;
      LusStackSize = Os_GaaStack[LusIdx].usStackSize;
      LulStackEmpty = LusStackSize;

      if((pStackArea != NULL_PTR) && (LusStackSize > OSIMP_ONE))
      {
        #if (OSIMP_STACK_MONITORING == STD_ON)
        /* pStackArea[OSIMP_ZERO] is for 'AAAAAAAA' */
        for(LusPos = OSIMP_ONE ; LusPos < LusStackSize; LusPos++)
        #else
        for(LusPos = OSIMP_ZERO ; LusPos < LusStackSize; LusPos++)
        #endif
        {
          /* polyspace +3 RTE:NIV [Justified:Medium] "Valid index" */
          /* polyspace +2 RTE:IDP [Justified:Medium] "Valid position" */
          if(pStackArea[LusPos] != OSIMP_STACK_EMPTY_PATTERN)
          {
            LulStackEmpty = LusPos;
            break;
          }
        }
        LulStackUsage = LusStackSize - LulStackEmpty;
		/* polyspace:begin<MISRA-C3:D4.14:Not a defect:Justify with annotations> Already checked wheter it is NULL or not */
        *pStackUsage = LulStackUsage * sizeof(Os_StackType);
        *pStackSize = LusStackSize * sizeof(Os_StackType);
		/* polyspace:end<MISRA-C3:D4.14> */
        LddStatusReturn = E_OK;
      }
    }
  }
  return LddStatusReturn;
}
#endif /* #if (OSIMP_DEBUG_STACKDEPTH == STD_ON) */


/***************************************************************************************
 ** Function Name        : OsImp_UpdateOsErrorInfo                                    **
 **                                                                                   **
 ** Service ID           : NA                                                         **
 **                                                                                   **
 ** Description          : This service is used to save OS error information.         **
 **                        API name, error reason and API parameter are saved to      **
 **                        'OsImp_GaaOsError'                                         **
 **                                                                                   **
 ** Sync/Async           : Synchronous                                                **
 **                                                                                   **
 ** Re-entrancy          : Non Re-entrant                                             **
 **                                                                                   **
 ** Input Parameters     : LddError      Error reason                                 **
 **                                      (range : 1 ~ 103)                            **
 **                                                                                   **
 ** InOut Parameters     : None                                                       **
 **                                                                                   **
 ** Output Parameters    : None                                                       **
 **                                                                                   **
 ** Return parameter     : Void                                                       **
 **                                                                                   **
 ** Preconditions        : NA                                                         **
 **                                                                                   **
 ** Remarks              : Global Variable(s)     :                                   **
 **                        OsImp_GulOsErrorCount, OsImp_GaaOsError,                   **
 **                        OsImp_GulOsLimitError, OsImp_GulOsStackFaultError          **
 **                                                                                   **
 **                        Function(s) invoked    :                                   **
 **                        Os_GetErrorEnumServiceId()                                 **
 **************************************************************************************/
/* polyspace +4 CODE-METRIC:VG [Justified:High] "using for Error Id" */
/* polyspace +3 CODE-METRIC:PATH [Justified:High] "using for Error Id" */
/* polyspace +2 CODE-METRIC:FXLN [Justified:High] "using for Error Id" */
/* polyspace +1 CODE-METRIC:CALLS [Justified:High] "using for Error Id" */
FUNC(void, OSIMP_CODE) OsImp_UpdateOsErrorInfo(StatusType LddError)
{
  OsImp_ErrorApiType LddServiceId;
  uint32 LulOsErrorQIndex;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if ((OSIMP_ERROR_HOOK == STD_ON) && (OSIMP_USE_GET_SERVICE_ID == STD_ON))
  switch (LddError)
  {
    case E_OS_STACKFAULT:
    case E_OS_PROTECTION_MEMORY:
    case E_OS_PROTECTION_TIME:
    case E_OS_PROTECTION_LOCKED:
    case E_OS_PROTECTION_EXCEPTION:
    case E_OS_PROTECTION_ARRIVAL:
    case E_OS_SYS_RAMECC:
    case E_OS_SYS_DFLASHECC:
    case E_OS_SYS_PFLASHECC:
    case E_OS_SYS_PANIC:
    case E_OS_SYS_NMI:
      LddServiceId = _NoAPI;
      break;
    default :
      LddServiceId = OsImp_GetErrorEnumServiceId();
      break;
  }
  #else
  LddServiceId = _NoAPI;
  #endif

  LulOsErrorQIndex = OsImp_GulOsErrorCount[OS_CORE_ID] & (uint32)OSIMP_MASK_OSERROR_BUF;
  OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].enApi = LddServiceId;
  OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].enErrorNo = OsImp_ToEnumError(LddError);
  #if ((OSIMP_ERROR_HOOK == STD_ON) && (OSIMP_USER_PARAMETER_ACCESS == STD_ON))
  switch (LddServiceId)
  {
    /* below OS APIs doesn't call error hook
     *
     * StartOS, ShutdownOS, GetActiveApplicationMode, CheckISRMemoryAccess,
     * CheckTaskMemoryAccess, GetApplicationID, CheckObjectAccess,
     * CheckObjectOwnership, GetNumberOfActivatedCores, GetCoreID,                                                   
     * StartCore, StartNonAutosarCore, ShutdownAllCores 
     * IOCService, GetCurrentApplicationID, */

    /* services for memory protection */
    #if (OSIMP_MEMORY_PROTECTION == STD_ON)
    #if (OSIMP_TRUSTED_FUNC_COUNT != OS_ZERO)
    case _CallTrustedFunction:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTrustedFunctionIndexId =
                                    OSError_CallTrustedFunction_FunctionIndex();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsTrustedFunctionParams =
                                   OSError_CallTrustedFunction_FunctionParams();
      break;
    #endif
    #endif /* #if (OS_MEMORY_PROTECTION == STD_ON) */

    /* services for OS-Application */
    #if (OSIMP_APPLICATION == STD_ON)
    case _TerminateApplication:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsApplicationId =
                                     OSError_TerminateApplication_Application();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsRestartOption =
                                   OSError_TerminateApplication_RestartOption();
      break;
    case _AllowAccess:
      break;
    case _GetApplicationState:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsApplicationId =
                                      OSError_GetApplicationState_Application();
      break;
    #endif /* (OS_APPLICATION == STD_ON) */

    /* services for Task */
    #if (OSIMP_TASK == STD_ON)
    case _ActivateTask:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                  OSError_ActivateTask_TaskID();
      break;
    case _TerminateTask:
      break;
    case _ChainTask:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                     OSError_ChainTask_TaskID();
      break;
    case _Schedule:
      break;
    case _GetTaskID:
      break;
    case _GetTaskState:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                  OSError_GetTaskState_TaskID();
      break;
    case _ActivateTaskAsyn:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                  OSError_ActivateTaskAsyn_Id();
      break;
    #endif /* #if (OS_TASK == STD_ON) */

    /* services for resource */
    #if (OSIMP_RESOURCE == STD_ON)
    case _GetResource:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsResourceId =
                                                    OSError_GetResource_ResID();
      break;
    case _ReleaseResource:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsResourceId =
                                                OSError_ReleaseResource_ResID();
      break;
    #endif /* #if (OS_RESOURCE == STD_ON) */

    /* services for event */
    #if (OSIMP_EVENT == STD_ON)
    case _SetEvent:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                      OSError_SetEvent_TaskID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsMask =
                                                        OSError_SetEvent_Mask();
      break;
    case _ClearEvent:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsMask =
                                                      OSError_ClearEvent_Mask();
      break;
    case _GetEvent:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                      OSError_GetEvent_TaskID();
      break;
    case _WaitEvent:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsMask =
                                                      OSError_WaitEvent_Mask();
      break;
    case _SetEventAsyn:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                                      OSError_SetEventAsyn_Id();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsMask =
                                                      OSError_SetEventAsyn_m();
      break;
    #endif /* #if (OS_EVENT == STD_ON) */

    /* services for alarm */
    #if (OSIMP_ALARM == STD_ON)
    case _GetAlarmBase:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId =
                                                 OSError_GetAlarmBase_AlarmID();
      break;
    case _GetAlarm:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId =
                                                     OSError_GetAlarm_AlarmID();
      break;
    case _SetRelAlarm:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId =
                                                  OSError_SetRelAlarm_AlarmID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsIncrement =
                                                OSError_SetRelAlarm_Increment();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsCycle =
                                                    OSError_SetRelAlarm_Cycle();
      break;
    case _SetAbsAlarm:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId =
                                                  OSError_SetAbsAlarm_AlarmID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsStart =
                                                    OSError_SetAbsAlarm_Start();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsCycle =
                                                    OSError_SetAbsAlarm_Cycle();
      break;
    case _CancelAlarm:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId =
                                                  OSError_CancelAlarm_AlarmID();
      break;
    #endif /* #if (OS_ALARM == STD_ON) */

    /* services for counter */
    #if (OSIMP_COUNTER == STD_ON)
    case _IncrementCounter:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsCounterId =
                                           OSError_IncrementCounter_CounterID();
      break;
    case _GetCounterValue:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsCounterId =
                                            OSError_GetCounterValue_CounterID();
      break;
    case _GetElapsedValue:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsCounterId =
                                            OSError_GetElapsedValue_CounterID();
      break;
    #endif /* #if (OS_COUNTER == STD_ON) */

    /* services for scheduletable */
    #if (OSIMP_SCHEDTABLE == STD_ON)
    case _StartScheduleTableRel:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                                OSError_StartScheduleTableRel_ScheduleTableID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsOffset =
                                         OSError_StartScheduleTableRel_Offset();
      break;
    case _StartScheduleTableAbs:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                                OSError_StartScheduleTableAbs_ScheduleTableID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsStart =
                                          OSError_StartScheduleTableAbs_Start();
      break;
    case _StopScheduleTable:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                                    OSError_StopScheduleTable_ScheduleTableID();
      break;
    case _NextScheduleTable:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId_From =
                                OSError_NextScheduleTable_ScheduleTableIDFrom();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsScheduleTableId_To =
                                  OSError_NextScheduleTable_ScheduleTableIDTo();
      break;
    #if (OSIMP_SCHED_EXPLICIT_SYNC == STD_ON)
    case _StartScheduleTableSynchron:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                           OSError_StartScheduleTableSynchron_ScheduleTableID();
      break;
    case _SyncScheduleTable:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                                    OSError_SyncScheduleTable_ScheduleTableID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsValue =
                                              OSError_SyncScheduleTable_Value();
      break;
    case _SetScheduleTableAsync:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                                OSError_SetScheduleTableAsync_ScheduleTableID();
      break;
    #endif /* #if (OS_SCHED_EXPLICIT_SYNC == STD_ON) */
    case _GetScheduleTableStatus:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsScheduleTableId =
                               OSError_GetScheduleTableStatus_ScheduleTableID();
      break;
    #endif /* #if (OS_SCHEDTABLE == STD_ON) */

    #if (OSIMP_SPINLOCK == STD_ON)
    case _GetSpinlock:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsSpinlockId =
                                               OSError_GetSpinlock_SpinlockId();
      break;
    case _ReleaseSpinlock:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsSpinlockId =
                                           OSError_ReleaseSpinlock_SpinlockId();
      break;
    case _TryToGetSpinlock:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsSpinlockId =
                                          OSError_TryToGetSpinlock_SpinlockId();
      break;
    #endif /* #if (OS_SPINLOCK == STD_ON) */

    #if ((OSIMP_TRUSTED_START_INDX != OS_ZERO) && (OSIMP_PERIPHERAL == STD_ON))
    case _ReadPeripheral8:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ReadPeripheral8_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressR =
                                          OSError_ReadPeripheral8_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsReadvalue =
                                          OSError_ReadPeripheral8_ReadValue();
      break;
    case _ReadPeripheral16:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ReadPeripheral16_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressR =
                                          OSError_ReadPeripheral16_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsReadvalue =
                                          OSError_ReadPeripheral16_ReadValue();
      break;
    case _ReadPeripheral32:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ReadPeripheral32_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressR =
                                          OSError_ReadPeripheral32_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsReadvalue =
                                          OSError_ReadPeripheral32_ReadValue();
      break;
    case _WritePeripheral8:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_WritePeripheral8_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressW =
                                          OSError_WritePeripheral8_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsWriteValue =
                                          OSError_WritePeripheral8_WriteValue();
      break;
    case _WritePeripheral16:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_WritePeripheral16_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressW =
                                          OSError_WritePeripheral16_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsWriteValue =
                                          OSError_WritePeripheral16_WriteValue();
      break;
    case _WritePeripheral32:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_WritePeripheral32_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressW =
                                          OSError_WritePeripheral32_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsWriteValue =
                                          OSError_WritePeripheral32_WriteValue();
      break;
    case _ModifyPeripheral8:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ModifyPeripheral8_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressM =
                                          OSError_ModifyPeripheral8_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsClearmask =
                                          OSError_ModifyPeripheral8_Clearmask();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar4.OsSetmask =
                                          OSError_ModifyPeripheral8_Setmask();
      break;
    case _ModifyPeripheral16:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ModifyPeripheral16_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressM =
                                          OSError_ModifyPeripheral16_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsClearmask =
                                          OSError_ModifyPeripheral16_Clearmask();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar4.OsSetmask =
                                          OSError_ModifyPeripheral16_Setmask();
      break;
    case _ModifyPeripheral32:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsArea =
                                          OSError_ModifyPeripheral32_Area();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsAddressM =
                                          OSError_ModifyPeripheral32_Address();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsClearmask =
                                          OSError_ModifyPeripheral32_Clearmask();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar4.OsSetmask =
                                          OSError_ModifyPeripheral32_Setmask();
      break;
    #endif /* #if ((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_PERIPHERAL == STD_ON)) */

    #if (OSIMP_CAT2_ISR_COUNT != OS_ZERO)
    case _DisableInterruptSource:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsISRId =
                                          OSError_DisableInterruptSource_ISRID();
      break;
    case _EnableInterruptSource:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsISRId =
                                          OSError_EnableInterruptSource_ISRID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsClearPending =
                                          OSError_EnableInterruptSource_ClearPending();
      break;
    case _ClearPendingInterrupt:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsISRId =
                                          OSError_ClearPendingInterrupt_ISRID();
      break;
    #endif /* #if (OS_CAT2_ISR_COUNT != OS_ZERO) */

    case _ControlIdle:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsCoreId =
                                                  OSError_ControlIdle_CoreID();
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsIdleMode =
                                                  OSError_ControlIdle_IdleMode();
      break;

    default:
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsAlarmId = OS_INVALID_VALUE;
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar2.OsStart = OS_INVALID_VALUE;
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar3.OsCycle = OS_INVALID_VALUE;
      OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar4.OsSetmask = OS_INVALID_VALUE;
      break;
  }
  #endif /* #if (OS_USER_PARAMETER_ACCESS == STD_ON) */

  if (E_OS_LIMIT == LddError)
  {
    OsImp_GulOsLimitError[OS_CORE_ID]++;
  }
  if (E_OS_STACKFAULT == LddError)
  {
    OsImp_GulOsStackFaultError[OS_CORE_ID]++;

    /* polyspace-begin RTE:IDP [Not a Defect] "array size is limited to number of core" */
    /* polyspace-begin RTE:NIV [Not a Defect] "array size is limited to number of core" */
    /* polyspace-begin RTE:OBAI [Not a Defect] "array size is limited to number of core" */
    /* polyspace-begin MISRA-C3:D4.1 [Not a Defect] "array size is limited to number of core" */
    /* polyspace-begin MISRA-C3:18.1 [Not a Defect] "array size is limited to number of core" */
    /* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Not a Defect] "array size is limited to number of core" */
    OsImp_GaaOsError[OS_CORE_ID][LulOsErrorQIndex].unPar1.OsTaskId =
                                          Os_GpStaticTask[OS_CORE_ID]->ddTaskId;
    /* polyspace-end RTE:IDP */
    /* polyspace-end RTE:NIV */
    /* polyspace-end RTE:OBAI */
    /* polyspace-end MISRA-C3:D4.9 */
    /* polyspace-end MISRA-C3:18.1 */
    /* polyspace-begin DEFECT:OUT_BOUND_ARRAY */
  }

  OsImp_GulOsErrorCount[OS_CORE_ID]++;
} /* End of Os_UpdateErrorHookInfo() */

/***********************************************************************************
 ** Function Name        : OsImp_SetLog                                           **
 **                                                                               **
 ** Service ID           : NA                                                     **
 **                                                                               **
 ** Description          : Set a log which indicates an Exception occurrence      **
 **                                                                               **
 ** Sync/Async           : Synchronous                                            **
 **                                                                               **
 ** Re-entrancy          : Re-entrant                                             **
 **                                                                               **
 ** Input Parameters     : LulLogValue                                            **
 **                                                                               **
 ** InOut Parameters     : None                                                   **
 **                                                                               **
 ** Output Parameters    : None                                                   **
 **                                                                               **
 ** Return parameter     : Void                                                   **
 **                                                                               **
 ** Preconditions        : NA                                                     **
 **                                                                               **
 ** Remarks              : Global Variable(s)     :                               **
 **                        OsImp_GulLog, OsImp_GusLogPos                          **
 **                                                                               **
 **                        Function(s) invoked    :                               **
 **                        None                                                   **
 **********************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_SetLog(OsImp_LogValueType LulLogValue)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  
  OsImp_GulLog[OS_CORE_ID][OsImp_GusLogPos[OS_CORE_ID]] = LulLogValue;
  OsImp_GusLogPos[OS_CORE_ID] = (OsImp_GusLogPos[OS_CORE_ID] + 1) % OSIMP_LOG_MAX;
}

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

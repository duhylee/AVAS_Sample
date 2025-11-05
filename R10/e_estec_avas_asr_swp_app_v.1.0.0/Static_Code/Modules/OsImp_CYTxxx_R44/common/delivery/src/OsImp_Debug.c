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
**  SRC-MODULE: OsImp_Debug.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Provision of Debug feature(CPU/IT Load, Stack Depth)          **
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
** 1.1.0     30-Apr-2025    YE.Lee        CP44STD-3748                        **
** 1.0.1     03-Apr-2025    YE.Lee        CP44STD-3117                        **
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/

/*******************************************************************************
**                      Polyspace begin                                       **
*******************************************************************************/
/* polyspace:begin<RTE:ABS_ADDR:Not a defect:Justify with annotations> Absolute address is needed to access MCU register */
/* polyspace:begin<RTE:OBAI:Not a defect:Justify with annotations> configured array index */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp_Debug.h"
/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/* polyspace-begin DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */
#if (OSIMP_DEBUG_CPULOAD == STD_ON)
#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
/** This global variable used to save elapsed CPU time. */
static VAR(uint32, OSIMP_VAR) OsImp_GulCPUTimeElapsed[OSIMP_CORE_COUNT];
/** This global variable used to save previous timestamp for CPU load. */
static VAR(uint32, OSIMP_VAR) OsImp_GulTimestampBefore[OSIMP_CORE_COUNT];
/** This global variable used to save idle time. */
static VAR(uint32, OSIMP_VAR) OsImp_GulCPUTimeInIdle[OSIMP_CORE_COUNT];
/** This global variable used to save interrupt time. */
static VAR(uint32, OSIMP_VAR) OsImp_GulCPUTimeInIT[OSIMP_CORE_COUNT];
/** This global variable used to save timestamp when enter idle mode. */
static VAR(uint32, OSIMP_VAR) OsImp_GulIdleEntryTime[OSIMP_CORE_COUNT];
/** This global variable used to save timestamp when enter interrupt context. */
static VAR(uint32, OSIMP_VAR) OsImp_GulITEntryTime[OSIMP_CORE_COUNT];
/** This global variable used to save count of measures. */
VAR(uint32, OSIMP_VAR) OsImp_GulMeasureCount[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_16
#include "MemMap.h"
/** This global variable used to save CPU load. */
VAR(uint16, OSIMP_VAR) OsImp_GusCPULoad[OSIMP_CORE_COUNT];
/** This global variable used to save Interrupt load. */
VAR(uint16, OSIMP_VAR) OsImp_GusITLoad[OSIMP_CORE_COUNT];
/** This global variable used to save peak CPU load. */
VAR(uint16, OSIMP_VAR) OsImp_GusCPULoadPeak[OSIMP_CORE_COUNT];
/** This global variable used to save peak Interrupt load. */
VAR(uint16, OSIMP_VAR) OsImp_GusITLoadPeak[OSIMP_CORE_COUNT];
/** This global variable used to save mean CPU load. */
VAR(uint16, OSIMP_VAR) OsImp_GusCPULoadMean[OSIMP_CORE_COUNT];
/** This global variable used to save mean Interrupt load. */
VAR(uint16, OSIMP_VAR) OsImp_GusITLoadMean[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_16
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
/** This global variable used to save sum of Interrupt load. */
VAR(uint64, OSIMP_VAR) OsImp_GullITLoadSum[OSIMP_CORE_COUNT];
/** This global variable used to save sum of CPU load. */
VAR(uint64, OSIMP_VAR) OsImp_GullCPULoadSum[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"


#define OSIMP_START_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
/** This global Variable used as a flag to hold idle mode. */
VAR(boolean, OSIMP_VAR) OsImp_GblInIdleMode[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_8
#include "MemMap.h"
/** This global Variable used to check the interrupt context. */
static VAR(uint8, OSIMP_VAR) OsImp_GucITCount[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_8
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
/** This global Variable indicates that Power Mode transition is occurred. */
static VAR(boolean, OSIMP_VAR) OsImp_GblPmTransFlag[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "MemMap.h"
#endif /* OSIMP_DEBUG_CPULOAD == STD_ON */
/* polyspace-end DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
static FUNC(void, OSIMP_CODE) OsImp_SumCPUTimeInIT(uint32 LulTimestampNow);
static FUNC(void, OSIMP_CODE) OsImp_UpdateCPULoad(uint32 LulTimestampNow);

/*************************************************************************************** 
 ** Function Name        : OsImp_InitCPULoad                                          ** 
 **                                                                                   ** 
 ** Service ID           : NA                                                         **   
 **                                                                                   ** 
 ** Description          : This function initializes CPU and IT load variables.       ** 
 **                                                                                   ** 
 ** Sync/Async           : Synchronous                                                ** 
 **                                                                                   ** 
 ** Re-entrancy          : Re-entrant                                                 ** 
 **                                                                                   ** 
 ** Input Parameters     : None                                                       ** 
 **                                                                                   ** 
 ** InOut parameter      : None                                                       ** 
 **                                                                                   ** 
 ** Output Parameters    : None                                                       ** 
 **                                                                                   ** 
 ** Return parameter     : Void                                                       ** 
 **                                                                                   ** 
 ** Preconditions        : NA                                                         ** 
 **                                                                                   ** 
 ** Remarks              : Global Variable(s)     :                                   ** 
 **                        OsImp_GulCPUTimeElapsed, OsImp_GulTimestampBefore,         ** 
 **                        OsImp_GulCPUTimeInIdle, OsImp_GulIdleEntryTime,            ** 
 **                        OsImp_GblInIdleMode, OsImp_GulCPUTimeInIT,                 ** 
 **                        OsImp_GulITEntryTime, OsImp_GucITCount, OsImp_GusCPULoad,  ** 
 **                        OsImp_GusITLoad, OsImp_GusCPULoadPeak, OsImp_GusITLoadPeak ** 
 **                        OsImp_GusCPULoadMean, OsImp_GusITLoadMean,                 ** 
 **                        OsImp_GullCPULoadSum, OsImp_GullITLoadSum,                 ** 
 **                        OsImp_GulMeasureCount                                      ** 
 **                                                                                   ** 
 **                        Function(s) invoked    :                                   ** 
 **                        None          **                                           ** 
***************************************************************************************/

FUNC(void, OSIMP_CODE) OsImp_InitCPULoad(void)
{ 
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  OsImp_GulCPUTimeElapsed[OS_CORE_ID] = OSIMP_ZERO;

/* polyspace:begin<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */
  OsImp_GulTimestampBefore[OS_CORE_ID] = OSIMP_GET_TIMESTAMP();
/* polyspace:end<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */

  /* Init value is set to ignore first measurement */
  OsImp_GulCPUTimeInIdle[OS_CORE_ID] = 0x7FFFFFFFu;
  OsImp_GulIdleEntryTime[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GblInIdleMode[OS_CORE_ID] = OSIMP_FALSE;

  OsImp_GulCPUTimeInIT[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GulITEntryTime[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GucITCount[OS_CORE_ID] = OSIMP_ZERO;

  OsImp_GusCPULoad[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GusITLoad[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GusCPULoadPeak[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GusITLoadPeak[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GusCPULoadMean[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GusITLoadMean[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GullCPULoadSum[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GullITLoadSum[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GulMeasureCount[OS_CORE_ID] = OSIMP_ZERO;

  OsImp_GblPmTransFlag[OS_CORE_ID] = OSIMP_FALSE;
}

/*********************************************************************************
 ** Function Name        : OsImp_CalcLoad                                       **
 **                                                                             **
 ** Service ID           : NA                                                   **
 **                                                                             **
 ** Description          : This service calculate load permillage.              **
 **                                                                             **
 ** Sync/Async           : Synchronous                                          **
 **                                                                             **
 ** Re-entrancy          : Re-entrant                                           **
 **                                                                             **
 ** Input Parameters     : LulInterval    Load calculation interval             **
 **                                       (range : 0 ~ OSIMP_TIMESTAMP_MAX)     **
 ** Input Parameters     : LulLoadTime    Load time in interval                 **
 **                                       (range : 0 ~ OSIMP_TIMESTAMP_MAX)     **
 ** InOut parameter      : None                                                 **
 **                                                                             **
 ** Output Parameters    : None                                                 **
 **                                                                             **
 ** Return parameter     : Load value(permill)                                  **
 **                        (range : 0 ~ 1000)                                   **
 **                                                                             **
 ** Preconditions        : None                                                 **
 **                                                                             **
 ** Remarks              : Global Variable(s)     :                             **
 **                        None                                                 **
 **                                                                             **
 **                        Function(s) invoked    :                             **
 **                        None                                                 **
 ********************************************************************************/
static FUNC(uint16, OSIMP_CODE) OsImp_CalcLoad(uint32 LulInterval, uint32 LulLoadTime)
{
  uint32 LulLoad;

  /* Prevent division by 0 */
  if (LulInterval == OSIMP_ZERO)
  /* polyspace<RTE: UNR : Not a defect : No Action Planned > This is for exceptional case. But this code has already been verified and no impact of this rule violation */
  {
    LulLoad = OSIMP_FULL_PERMILLAGE;
  }
  /* Invalid parameter */
  else if (LulInterval < LulLoadTime)
  {
    LulLoad = OSIMP_FULL_PERMILLAGE;
  }
  /* Prevent loss of calculation result */
  else if (LulInterval < (OSIMP_TIMESTAMP_MAX/OSIMP_FULL_PERMILLAGE))
  {
    LulLoad = (LulLoadTime * OSIMP_FULL_PERMILLAGE) / LulInterval;
  }
  else
  {
    LulLoad = LulLoadTime / (LulInterval / OSIMP_FULL_PERMILLAGE);
  }
  return (uint16)LulLoad;
}

/**********************************************************************************************
 ** Function Name        : OsImp_ITEntryForCPULoad                                           **
 **                                                                                          **
 ** Service ID           : NA                                                                **
 **                                                                                          **
 ** Description          : Update idle time.                                                 **
 **                        Start CPU occupancy time measure in Interrupt.                    **
 **                                                                                          **
 ** Sync/Async           : Synchronous                                                       **
 **                                                                                          **
 ** Re-entrancy          : Non Re-entrant                                                    **
 **                                                                                          **
 ** Input Parameters     : None                                                              **
 **                                                                                          **
 ** InOut parameter      : None                                                              **
 **                                                                                          **
 ** Output Parameters    : None                                                              **
 **                                                                                          **
 ** Return parameter     : Void                                                              **
 **                                                                                          **
 ** Preconditions        : NA                                                                **
 **                                                                                          **
 ** Remarks              : Global Variable(s)     :                                          **
 **                        OsImp_GulCPUTimeInIdle, OsImp_GulIdleEntryTime,                   **
 **                        OsImp_GblInIdleMode, OsImp_GulITEntryTime, OsImp_GucITCount       **
 **                                                                                          **
 **                        Function(s) invoked    :                                          **
 **                        None                                                              **
 *********************************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_ITEntryForCPULoad(void)
{
  uint32 LulTimestampNow;
  uint32 LulCPUTimeInIdle;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

/* polyspace:begin<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */
  LulTimestampNow =  OSIMP_GET_TIMESTAMP();
/* polyspace:end<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Sum CPU time in IDLE */
  if (OsImp_GblInIdleMode[OS_CORE_ID] == OSIMP_TRUE)
  {
    OsImp_GblInIdleMode[OS_CORE_ID] = OSIMP_FALSE;

    if (LulTimestampNow >= OsImp_GulIdleEntryTime[OS_CORE_ID])
    {
      LulCPUTimeInIdle = (LulTimestampNow - OsImp_GulIdleEntryTime[OS_CORE_ID]);
    }
    else
    {
      LulCPUTimeInIdle = (OSIMP_TIMESTAMP_MAX - OsImp_GulIdleEntryTime[OS_CORE_ID]);
      LulCPUTimeInIdle += (LulTimestampNow + OSIMP_ONE);
    }

    /* add to OsImp_GulCPUTimeInIdle the duration of idle mode */
    OsImp_GulCPUTimeInIdle[OS_CORE_ID] += LulCPUTimeInIdle;
  }

  /* Record IT entry time */
  if (OsImp_GucITCount[OS_CORE_ID] == OSIMP_ZERO)
  {
    OsImp_GulITEntryTime[OS_CORE_ID] = LulTimestampNow;
  }
  OsImp_GucITCount[OS_CORE_ID]++;
}

/************************************************************************************
 ** Function Name        : OsImp_SumCPUTimeInIT                                    **
 **                                                                                **
 ** Service ID           : NA                                                      **
 **                                                                                **
 ** Description          : Update CPU time used in ISR.                            **
 **                                                                                **
 ** Sync/Async           : Synchronous                                             **
 **                                                                                **
 ** Re-entrancy          : Non Re-entrant                                          **
 **                                                                                **
 ** Input Parameters     : LulTimestampNow    Current timestamp                    **
 **                                           (range : 0 ~ OSIMP_TIMESTAMP_MAX)    **
 ** InOut Parameters     : None                                                    **
 **                                                                                **
 ** Output Parameters    : None                                                    **
 **                                                                                **
 ** Return parameter     : Void                                                    **
 **                                                                                **
 ** Preconditions        : NA                                                      **
 **                                                                                **
 ** Remarks              : Global Variable(s)     :                                **
 **                        OsImp_GulCPUTimeInIT, OsImp_GulITEntryTime              **
 **                                                                                **
 **                        Function(s) invoked    :                                **
 **                        None                                                    **
 ***********************************************************************************/
static FUNC(void, OSIMP_CODE) OsImp_SumCPUTimeInIT(uint32 LulTimestampNow)
{
  uint32 LulCPUTimeInIT;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace<MISRA-C3:D4.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* polyspace<MISRA-C3:18.1:Not a defect:Justify with annotations> pre-defined index is used */
  if (LulTimestampNow >= OsImp_GulITEntryTime[OS_CORE_ID])
  {
    LulCPUTimeInIT = (LulTimestampNow - OsImp_GulITEntryTime[OS_CORE_ID]);
  }
  else
  {
    LulCPUTimeInIT = (OSIMP_TIMESTAMP_MAX - OsImp_GulITEntryTime[OS_CORE_ID]);
    LulCPUTimeInIT += (LulTimestampNow + OSIMP_ONE);
  }

  /* add to OsImp_GulCPUTimeInIT the duration of ISR */
  OsImp_GulCPUTimeInIT[OS_CORE_ID] += LulCPUTimeInIT;
}
/************************************************************************************
 ** Function Name        : OsImp_UpdateCPULoad                                     **
 **                                                                                **
 ** Service ID           : NA                                                      **
 **                                                                                **
 ** Description          : This service update CPU and IT load value               **
 **                                                                                **
 ** Sync/Async           : Synchronous                                             **
 **                                                                                **
 ** Re-entrancy          : Non Re-entrant                                          **
 **                                                                                **
 ** Input Parameters     : LulTimestampNow    Current timestamp                    **
 **                                           (range : 0 ~ OSIMP_TIMESTAMP_MAX)    **
 **                                                                                **
 ** InOut Parameters     : None                                                    **
 **                                                                                **
 ** Output Parameters    : None                                                    **
 **                                                                                **
 ** Return parameter     : Void                                                    **
 **                                                                                **
 ** Preconditions        : NA                                                      **
 **                                                                                **
 ** Remarks              : Global Variable(s)     :                                **
 **                        OsImp_GulCPUTimeElapsed, OsImp_GulCPUTimeInIdle,        **
 **                        OsImp_GusCPULoad, OsImp_GusITLoad,                      **
 **                        OsImp_GusCPULoadPeak, OsImp_GusITLoadPeak,              **
 **                        OsImp_GusCPULoadMean, OsImp_GusITLoadMean,              **
 **                        OsImp_GullITLoadSum, OsImp_GullCPULoadSum               **
 **                                                                                **
 **                        Function(s) invoked    :                                **
 **                        OsImp_SumCPUTimeInIT(), OsImp_CalcLoad()                **
 ***********************************************************************************/
static FUNC(void, OSIMP_CODE) OsImp_UpdateCPULoad(uint32 LulTimestampNow)
{
  uint32 LulLoadTime;
  uint32 LulMeasureCount;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Calculate CPU load */
  LulLoadTime = OsImp_GulCPUTimeElapsed[OS_CORE_ID] - OsImp_GulCPUTimeInIdle[OS_CORE_ID];
  OsImp_GusCPULoad[OS_CORE_ID] = OsImp_CalcLoad(OsImp_GulCPUTimeElapsed[OS_CORE_ID], LulLoadTime);
  /* Calculate IT load */
  /* If current context is ISR */
  if (OsImp_GucITCount[OS_CORE_ID] > OSIMP_ZERO)
  {
    OsImp_SumCPUTimeInIT(LulTimestampNow);
    /* Updating Interrupt entry time is required
      * when call this function in ISR */
    OsImp_GulITEntryTime[OS_CORE_ID] = LulTimestampNow;
  }
  OsImp_GusITLoad[OS_CORE_ID] = OsImp_CalcLoad(OsImp_GulCPUTimeElapsed[OS_CORE_ID],
                                                OsImp_GulCPUTimeInIT[OS_CORE_ID]);

  /* Update peak load */
  /* Exclude illegal output of CPU load  */
  if ((OsImp_GusCPULoad[OS_CORE_ID] <= OSIMP_FULL_PERMILLAGE) &&
      (OsImp_GusCPULoad[OS_CORE_ID] > OsImp_GusCPULoadPeak[OS_CORE_ID]))
  {
    OsImp_GusCPULoadPeak[OS_CORE_ID] = OsImp_GusCPULoad[OS_CORE_ID];
  }

  if ((OsImp_GusITLoad[OS_CORE_ID] <= OSIMP_FULL_PERMILLAGE) &&
      (OsImp_GusITLoad[OS_CORE_ID] > OsImp_GusITLoadPeak[OS_CORE_ID]))
  {
    OsImp_GusITLoadPeak[OS_CORE_ID] = OsImp_GusITLoad[OS_CORE_ID];
  }

  /* Update mean load */
  /* polyspace:begin<RTE:UNR:Not a defect:Justify with annotations> According to operation, it could be reached */
  if(OsImp_GulMeasureCount[OS_CORE_ID] < OSIMP_MEASURECOUNT_MAX)
  {
    OsImp_GulMeasureCount[OS_CORE_ID]++;
  }
  /* polyspace:end<RTE:UNR> */
  LulMeasureCount = OsImp_GulMeasureCount[OS_CORE_ID];

  OsImp_GullITLoadSum[OS_CORE_ID] += OsImp_GusITLoad[OS_CORE_ID];
  OsImp_GullCPULoadSum[OS_CORE_ID] += OsImp_GusCPULoad[OS_CORE_ID];
  /* polyspace-begin DEFECT:UINT_CONV_OVFL [Justified:Low] "Casting to uint16 is not problem because of division can cover" */
  OsImp_GusITLoadMean[OS_CORE_ID] = (uint16)(OsImp_GullITLoadSum[OS_CORE_ID] /
    LulMeasureCount);
  OsImp_GusCPULoadMean[OS_CORE_ID] = (uint16)(OsImp_GullCPULoadSum[OS_CORE_ID] /
    LulMeasureCount);
  /* polyspace-end DEFECT:UINT_CONV_OVFL [Justified:Low] "Casting to uint16 is not problem because of division can cover" */
  if(LulMeasureCount == OSIMP_MEASURECOUNT_MAX)
  {
    OsImp_GulMeasureCount[OS_CORE_ID] = OSIMP_ZERO;
    OsImp_GullITLoadSum[OS_CORE_ID] = OSIMP_ZERO;
    OsImp_GullCPULoadSum[OS_CORE_ID] = OSIMP_ZERO;
  }
}
/*******************************************************************************
 ** Function Name        : OsImp_ITExitForCPULoad                             **
 **                                                                           **
 ** Service ID           : NA                                                 **
 **                                                                           **
 ** Description          : Stop CPU occupancy time measure in Interrupt.      **
 **                                                                           **
 ** Sync/Async           : Synchronous                                        **
 **                                                                           **
 ** Re-entrancy          : Non Re-entrant                                     **
 **                                                                           **
 ** Input Parameters     : None                                               **
 **                                                                           **
 ** InOut Parameters     : None                                               **
 **                                                                           **
 ** Output Parameters    : None                                               **
 **                                                                           **
 ** Return Parameters    : None                                               **
 **                                                                           **
 ** Return parameter     : Void                                               **
 **                                                                           **
 ** Preconditions        : NA                                                 **
 **                                                                           **
 ** Remarks              : Global Variable(s)     :                           **
 **                        OsImp_GucITCount                                   **
 **                                                                           **
 **                        Function(s) invoked    :                           **
 **                        OsImp_SumCPUTimeInIT()                             **
 ******************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_ITExitForCPULoad(void)
{
  uint32 LulTimestampNow;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
/* polyspace:begin<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */
  LulTimestampNow = OSIMP_GET_TIMESTAMP();
/* polyspace:end<MISRA-C:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Sum CPU time in IT */
  OsImp_GucITCount[OS_CORE_ID]--;
  if (OsImp_GucITCount[OS_CORE_ID] == OSIMP_ZERO)
  {
    OsImp_SumCPUTimeInIT(LulTimestampNow);
  }
}

/*******************************************************************************************
 ** Function Name        : OsImp_MeasureCPULoad                                           **
 **                                                                                       **
 ** Service ID           : NA                                                             **
 **                                                                                       **
 ** Description          : This service measures CPU and IT load.                         **
 **                                                                                       **
 ** Sync/Async           : Synchronous                                                    **
 **                                                                                       **
 ** Re-entrancy          : Re-entrant                                                     **
 **                                                                                       **
 ** Input Parameters     : None                                                           **
 **                                                                                       **
 ** InOut Parameters     : None                                                           **
 **                                                                                       **
 ** Output Parameters    : None                                                           **
 **                                                                                       **
 ** Return parameter     : Void                                                           **
 **                                                                                       **
 ** Preconditions        : NA                                                             **
 **                                                                                       **
 ** Remarks              : Global Variable(s)     :                                       **
 **                        OsImp_GulCPUTimeElapsed, OsImp_GulTimestampBefore,             **
 **                        OsImp_GulCPUTimeInIdle, OsImp_GblPmTransFlag,                  **
 **                                                                                       **
 **                        Function(s) invoked    :                                       **
 **                        OsImp_UpdateCPULoad()                                          **
 ******************************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_MeasureCPULoad(void)
{
  uint32 LulTimestampNow;
  uint32 LulCPUTimeElapsed;
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace<MISRA-C3:11.3:Not a defect:Justify with annotations> pointer to integral type should be used to access register */
  LulTimestampNow = OSIMP_GET_TIMESTAMP();

  /* polyspace<MISRA-C3:D4.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* polyspace<MISRA-C3:18.1:Not a defect:Justify with annotations> pre-defined index is used */
  /* Get the elapsed time since entering here last. */
  if (LulTimestampNow > OsImp_GulTimestampBefore[OS_CORE_ID])
  {
    LulCPUTimeElapsed = (LulTimestampNow - OsImp_GulTimestampBefore[OS_CORE_ID]);
  }
  else if (LulTimestampNow < OsImp_GulTimestampBefore[OS_CORE_ID])
  {
    LulCPUTimeElapsed = (OSIMP_TIMESTAMP_MAX - OsImp_GulTimestampBefore[OS_CORE_ID]);
    LulCPUTimeElapsed += (LulTimestampNow + OSIMP_ONE);
  }
  else
  {
    LulCPUTimeElapsed = OSIMP_TIMESTAMP_MAX;
  }
  OsImp_GulTimestampBefore[OS_CORE_ID] = LulTimestampNow;

  /* polyspace:begin<RTE:UNR:Not a defect:Justify with annotations> According to operation, it could be reached */
  /* If entering to Low Power Mode, restart CPU Load measure */
  if (OsImp_GblPmTransFlag[OS_CORE_ID] == OSIMP_TRUE)
  {
    OsImp_GblPmTransFlag[OS_CORE_ID] = OSIMP_FALSE;
    OsImp_SetLog(OSIMP_LOG_H2L);
  }
  /* OsImp_GulCPUTimeElapsed overflows */
  else if ((OSIMP_TIMESTAMP_MAX - OsImp_GulCPUTimeElapsed[OS_CORE_ID]) < LulCPUTimeElapsed)
  {
    OsImp_SetLog(OSIMP_LOG_ELAPSEDTIME_FAIL);
  }
  else
  {
    OsImp_GulCPUTimeElapsed[OS_CORE_ID] += LulCPUTimeElapsed;
    /* In case that OS enters the idle state rarely
     * or measurement interval is too small
     */
    if (OsImp_GulCPUTimeElapsed[OS_CORE_ID] < OsImp_GulCPUTimeInIdle[OS_CORE_ID])
    {
      OsImp_SetLog(OSIMP_LOG_IDLETIME_FAIL);
    }
    else if(OsImp_GulCPUTimeElapsed[OS_CORE_ID] < OsImp_GulCPUTimeInIT[OS_CORE_ID])
    {
      OsImp_SetLog(OSIMP_LOG_ITTIME_FAIL);
    }
    else
    {
      OsImp_UpdateCPULoad(LulTimestampNow);
    }
  }
  /* polyspace:end<RTE:UNR> */
  /* Restart measurement */
  OsImp_GulCPUTimeElapsed[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GulCPUTimeInIdle[OS_CORE_ID] = OSIMP_ZERO;
  OsImp_GulCPUTimeInIT[OS_CORE_ID] = OSIMP_ZERO;
}
/* polyspace:end<RTE:UNR:Not a defect:Justify with annotations> This code occurs by hardware failure not by software */
/*************************************************************************************
 ** Function Name        : OsImp_SetIdleForCPULoad                                  **
 **                                                                                 **
 ** Service ID           : NA                                                       **
 **                                                                                 **
 ** Description          : Start CPU idle time measure and enter wait state         **
 **                                                                                 **
 ** Sync/Async           : Synchronous                                              **
 **                                                                                 **
 ** Re-entrancy          : None Re-entrant                                          **
 **                                                                                 **
 ** Input Parameters     : None                                                     **
 **                                                                                 **
 ** InOut Parameters     : None                                                     **
 **                                                                                 **
 ** Output Parameters    : None                                                     **
 **                                                                                 **
 ** Return parameter     : Void                                                     **
 **                                                                                 **
 ** Preconditions        : NA                                                       **
 **                                                                                 **
 ** Remarks              : Global Variable(s)     :                                 **
 **                        OsImp_GblInIdleMode, OsImp_GulIdleEntryTime,             **
 **                                                                                 **
 **                        Function(s) invoked    :                                 **
 **                        None                                                     **        
 ************************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_SetIdleForCPULoad(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
  Os_OldLevel_T LddGlobalIE;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace:begin<RTE:UNR:Not a defect:Justify with annotations> According to operation, it could be reached */
  if (OsImp_GblInIdleMode[OS_CORE_ID] == OSIMP_FALSE)
  {
    #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
    LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();
    #endif

    OsImp_GblInIdleMode[OS_CORE_ID] = OSIMP_TRUE;
	/* polyspace<MISRA-C:11.3:Not a defect:Justify with annotations> This is to access registers which are assigned to absolute address  */
    OsImp_GulIdleEntryTime[OS_CORE_ID] = OSIMP_GET_TIMESTAMP();

    #if ((OSIMP_ISR_COUNT != OS_PRE_ZERO) || (OSIMP_MULTICORE == STD_ON))
    OS_RESTORE_INTERRUPTS(LddGlobalIE);
    #endif
  }
}

/***********************************************************************************
 ** Function Name        : OsImp_DebugH2L                                         **
 **                                                                               **
 ** Service ID           : NA                                                     **
 **                                                                               **
 ** Description          : Set a flag which indicates Power Mode transition       **
 **                        This function is called at PM transition               **
 **                        (High Power -> Low Power)                              **
 **                                                                               **
 ** Sync/Async           : Synchronous                                            **
 **                                                                               **
 ** Re-entrancy          : Non Re-entrant                                         **
 **                                                                               **
 ** Input Parameters     : None                                                   **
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
 **                        OsImp_GblPmTransFlag                                   **
 **                                                                               **
 **                        Function(s) invoked    :                               **
 **                        None                                                   **
 **********************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_DebugH2L(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  OsImp_GblPmTransFlag[OS_CORE_ID] = OSIMP_TRUE;
  
}
#endif /* if (OSIMP_DEBUG_CPULOAD == STD_ON) */

#if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
/* polyspace-begin MISRA-C3:18.1 [Justified:Medium] "Checked array index is used" */
/*******************************************************************************
 ** Function Name        : OsImp_FillStackPattern                             **
 **                                                                           **
 ** Service ID           : NA                                                 **
 **                                                                           **
 ** Description          : This service is used to fill stack pattern         **
 **                                                                           **
 ** Sync/Async           : Synchronous                                        **
 **                                                                           **
 ** Re-entrancy          : None Re-entrant                                    **
 **                                                                           **
 ** Input Parameters     : None                                               **
 **                                                                           **
 ** InOut Parameters     : None                                               **
 **                                                                           **
 ** Output Parameters    : None                                               **
 **                                                                           **
 ** Return parameter     : Void                                               **
 **                                                                           **
 ** Preconditions        : NA                                                 **
 **                                                                           **
 ** Remarks              : Global Variable(s)     :                           **
 **                        Os_GaaStack                                        **
 **                                                                           **
 **                        Function(s) invoked    :                           **
 **                        None                                               **
 ******************************************************************************/
FUNC(void, OSIMP_CODE) OsImp_FillStackPattern(void)
{
  #if (OSIMP_MULTICORE == STD_ON)
  CoreIDType coreID = GetCoreID();
  #endif
  Os_StackType* pStackArea;
  uint16 LusStackSize;
  uint16 LusIdx;
  uint16 LusPos;

  #if (OSIMP_MULTICORE == STD_ON)
  if(coreID == OS_CORE_ID_MASTER)
  #endif
  {
    for(LusIdx = OSIMP_ZERO; LusIdx < OSIMP_STACK_COUNT; LusIdx++)
    {
      pStackArea = Os_GaaStack[LusIdx].pStackArea;
      LusStackSize = Os_GaaStack[LusIdx].usStackSize;
      /* polyspace +1 RTE:UNR [Justified:Low] "Need to check NULL_PTR" */
      if((pStackArea != NULL_PTR) && (LusStackSize > OSIMP_ONE))
      {
        #if (OSIMP_STACK_MONITORING == STD_ON)
        /* pStackArea[OSIMP_ZERO] is for 'AAAAAAAA' */
        for(LusPos = OSIMP_ONE ; LusPos < LusStackSize; LusPos++)
        #else
        for(LusPos = OSIMP_ZERO ; LusPos < LusStackSize; LusPos++)
        #endif
        {
          /* polyspace +2 RTE:IDP [Justified:Medium] "Valid position" */
          pStackArea[LusPos] = OSIMP_STACK_EMPTY_PATTERN;
        }
      }
    }
  }
}

/* polyspace-end MISRA-C3:18.1 */
#endif /* #if (OSIMP_DEBUG_STACKDEPTH == STD_ON) */

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace:end<RTE:ABS_ADDR> */
/* polyspace:end<RTE:OBAI> */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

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
**  SRC-MODULE: OsImp.h                                                       **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Header file for OS Improvement Code                           **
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
** 1.1.0     30-Apr-2025    YE.Lee        CP44STD-3748                        **
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/

#ifndef OSIMP_H
#define OSIMP_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp_Cfg.h"

/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/

/** OsImp Internal Macros for values */
#define OSIMP_FALSE                              ((uint8) 0x00)
#define OSIMP_TRUE                               ((uint8) 0x01)
#define OSIMP_ZERO                               0x00
#define OSIMP_PRE_ZERO                           0x00
#define OSIMP_PRE_ONE                            0x01
#define OSIMP_ONE                                0x01
#define OSIMP_TWO                                0x02
#define OSIMP_THREE                              0x03
#define OSIMP_FOUR                               0x04
#define OSIMP_FIVE                               0x05
#define OSIMP_SIX                                0x06
#define OSIMP_SEVEN                              0x07
#define OSIMP_EIGHT                              0x08
#define OSIMP_NINE                               0x09
#define OSIMP_TEN                                0x0A

/** This data type identifies log value of Exceptions */
typedef uint32 OsImp_LogValueType;

/** Max count of log */
#define OSIMP_LOG_MAX              (uint16)10
#define OSIMP_LOG_NONE             (OsImp_LogValueType)0u
#define OSIMP_LOG_ELAPSEDTIME_FAIL (OsImp_LogValueType)1u
#define OSIMP_LOG_IDLETIME_FAIL    (OsImp_LogValueType)2u
#define OSIMP_LOG_ITTIME_FAIL      (OsImp_LogValueType)3u
#define OSIMP_LOG_H2L              (OsImp_LogValueType)4u


/** This structure holds the CPU and Interrupt Load value. */
typedef struct
{
  uint16 usCPULoad;     /* Current CPU Load value */
  uint16 usCPULoadPeak; /* CPU Load Peak value after value reset */
  uint16 usCPULoadMean; /* CPU Load Mean value */
  uint16 usITLoad;      /* Current Interrupt Load value */
  uint16 usITLoadPeak;  /* Interrupt Load Peak value after value reset */
  uint16 usITLoadMean;  /* Interrupt Load Mean value */
} OsImp_LoadType;

#define OSIMP_START_SEC_VAR_CLEARED_16
#include "MemMap.h"
/** This global variable used to save position of logs */
extern VAR(uint16, OSIMP_VAR) OsImp_GusLogPos[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_16
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
/** This global variable used to save logs */
extern VAR(OsImp_LogValueType, OSIMP_VAR) OsImp_GulLog[OSIMP_CORE_COUNT][OSIMP_LOG_MAX];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"
extern FUNC(void, OSIMP_CODE) OsImp_Init(void);
extern FUNC(void, OSIMP_CODE) OsImp_UpdateOsErrorInfo(StatusType LddError);
extern FUNC(void, OSIMP_CODE) OsImp_SetLog(OsImp_LogValueType LulLogValue);

#if (OSIMP_DEBUG_CPULOAD == STD_ON)
extern FUNC(void, OSIMP_CODE) OsImp_UserGetCPULoad(
                 CONSTP2VAR(OsImp_LoadType, AUTOMATIC, OSIMP_VAR) LpLoad, boolean restart);
extern FUNC(void, OSIMP_CODE) OsImp_RestartMeanLoad(void);
extern FUNC(void, OSIMP_CODE) OsImp_ClearCPULoadPeak(void);
extern FUNC(void, OSIMP_CODE) OsImp_ClearITLoadPeak(void);
#endif /* #if (OSIMP_DEBUG_CPULOAD == STD_ON) */
#if (OSIMP_DEBUG_STACKDEPTH == STD_ON)
extern FUNC(StatusType, OSIMP_CODE) OsImp_GetMaxStackUsage(TaskType LddTaskId, uint32* pStackUsage, uint32* pStackSize);
#endif /* #if (OSIMP_DEBUG_STACKDEPTH == STD_ON) */

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"



#endif /* OSIMP_H */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/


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
**  SRC-MODULE: DataLog.h                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : DataLog                                                       **
**                                                                            **
**  PURPOSE   : Header file for DataLog                                       **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.3     29-Aug-2025    Hongsuk Kim   CP44-6741                           **
** 2.0.2     31-Mar-2025    Hongsuk Kim   CP44-14187 CP44STD-802              **
** 2.0.0     30-Aug-2024    Junyoung Jung CP44-7635                           **
*******************************************************************************/

#ifndef DATALOG_H
#define DATALOG_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "DataLog_Types.h"
#include "DataLog_Ram.h"
#include "ComM.h"
#include "EcuM.h"
#include "HwResource.h"

#if (SWP_USE_DATALOG == STD_ON)
#include "NvM.h"
#include "Dcm_Version.h"
#endif

/*******************************************************************************
**                      Common Published Information                          **
*******************************************************************************/
#define DATALOG_MODULE_ID                0x0800u

/*******************************************************************************
**                                  Macros                                    **
*******************************************************************************/
/* Instance ID for Det */
#define DATALOG_INSTANCE_ID              0x00u

/* Service ID for DataLog_MainFunction */
#define DATALOG_MAINFUNCTION_SID         0x00u
/* Service ID for DataLog_GenericMode */
#define DATALOG_GENERICMODE_SID          0x01u
/* Service ID for DataLog_ComMMode */
#define DATALOG_COMMODE_SID              0x02u
/* Service ID for DataLog_SetSleepConditionLog */
#define DATALOG_SETSLEEPCONDITIONLOG_SID 0x0au
/* Service ID for DataLog_ConditionCheckRead */
#define DATALOG_CONDITIONCHECKREAD_SID   0x0eu
/* Service ID for DataLog_ReadData */
#define DATALOG_READDATA_SID             0x0fu
/* Service ID for DataLog_WriteData */
#define DATALOG_WRITEDATA_SID            0x10u
/* Service ID for DataLog_GetNvLog */
#define DATALOG_GETNVLOG_SID             0x11u

/* polyspace-begin MISRA2012:D4.9 [Justified:Low] "For unused parameter" */
#define DATALOG_UNUSED_PTR(x)                                                                                          \
  do                                                                                                                   \
  {                                                                                                                    \
    if ((x) != NULL_PTR)                                                                                               \
    {                                                                                                                  \
    }                                                                                                                  \
  } while (0)
#define DATALOG_UNUSED(x)           (void)(x)
/* polyspace-end MISRA2012:D4.9 */

/*
 * This is a limitation of DataLog, not ComM.
 * The actual ComM Channel ID can be 32 or higher, but DataLog only uses up to 31.
 */
#define DATALOG_COMM_CHANNEL_ID_MAX 31u

/*
 * This is a limitation of DataLog for generic purpose.
 * DataLog can support user-configured conditions up to 24.
 */
#define DATALOG_GENERIC_MODE_ID_MAX 23u

/*
 * These items set how long to wait and save logs when
 * "SLEEP transition delay / RUN transition delay after wakeup" occurs.
 * Indicates the number of times DataLog_MainFunction() is called.
 */

/*
 * Criteria for determining that there is an issue with
 * delayed RUN transition after wakeup
 * Number of times MainFunction is called after wakeup until RUN transition
 */
#define DATALOG_DELAY_WAKEUP_LIMIT  5u

/*
 * Criteria for determining that there is an issue with
 * delayed SLEEP transition after a SLEEP request
 * Number of times MainFunction is called after a SLEEP request
 * until the BswM Rule is passed
 */
#define DATALOG_DELAY_SLEEP_LIMIT   50u

#if (SWP_USE_DATALOG == STD_ON)
/* NvMBlock for DataLog */
#if defined(NvMBlock_DataLog)                              /* NvM R44 */
#define DATALOG_NVMBLOCK_ID NvMBlock_DataLog
#elif defined(NvMConf_NvMBlockDescriptor_NvMBlock_DataLog) /* NvM R40 */
#define DATALOG_NVMBLOCK_ID NvMConf_NvMBlockDescriptor_NvMBlock_DataLog
#else
#error "Check configuration for NvMBlock_DataLog"
#endif
#endif /* (SWP_USE_DATALOG == STD_ON) */

/* Dcm Module Software Version Information */
#define DCM_VERSION_AR_RELEASE_MAJOR_VERSION_FOUR  (0x4u)
#define DCM_VERSION_AR_RELEASE_MINOR_VERSION_THREE (0x3u)

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define DATALOG_START_SEC_CODE
#include "MemMap.h"

extern FUNC(void, DATALOG_CODE) DataLog_GenericMode(uint8 id, boolean allow);

extern FUNC(void, DATALOG_CODE) DataLog_ComMMode(NetworkHandleType channel, ComM_ModeType mode);

extern FUNC(void, DATALOG_CODE) DataLog_NvMLowPowerAllow(boolean allow);

extern FUNC(void, DATALOG_CODE) DataLog_RamTstLowPowerAllow(boolean allow);

extern FUNC(void, DATALOG_CODE) DataLog_RomTstLowPowerAllow(boolean allow);

extern FUNC(void, DATALOG_CODE) DataLog_IoHwAbLowPowerAllow(boolean allow);

extern FUNC(void, DATALOG_CODE) DataLog_EcuMMode(DataLog_EcuMModeType mode);

extern FUNC(void, DATALOG_CODE) DataLog_SetSleepSequence(DataLog_SleepSeqType seq);

extern FUNC(DataLog_SleepSeqType, DATALOG_CODE) DataLog_GetSleepSequence(void);

extern FUNC(void, DATALOG_CODE) DataLog_SetSleepConditionLog(void);

extern FUNC(uint32, DATALOG_CODE) DataLog_GetSleepConditionLog(void);

extern FUNC(void, DATALOG_CODE) DataLog_SetSleepOKLog(void);

extern FUNC(void, DATALOG_CODE) DataLog_SetWakeupEventLog(void);

extern FUNC(Std_ReturnType, DATALOG_CODE)
    DataLog_ConditionCheckRead(P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DATALOG_APPL_DATA) ErrorCode);

#if (SWP_USE_DATALOG == STD_ON)
extern FUNC(Std_ReturnType, DATALOG_CODE) DataLog_ReadData(P2VAR(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data);
#else  /* (SWP_USE_DATALOG == STD_ON) */
extern FUNC(Std_ReturnType, DATALOG_CODE) DataLog_ReadData(P2CONST(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data);
#endif /* (SWP_USE_DATALOG == STD_ON) */

extern FUNC(Std_ReturnType, DATALOG_CODE)
    DataLog_WriteData(P2CONST(uint8, AUTOMATIC, DATALOG_APPL_DATA) Data,
                      P2VAR(Dcm_NegativeResponseCodeType, AUTOMATIC, DATALOG_APPL_DATA) ErrorCode);

#ifndef RTE_RUNNABLE_DataLog_GetNvLog
extern FUNC(Std_ReturnType, DATALOG_CODE) DataLog_GetNvLog(P2VAR(uint32, AUTOMATIC, DATALOG_APPL_DATA) NvLog);
#endif

#define DATALOG_STOP_SEC_CODE
#include "MemMap.h"

#endif /* DATALOG_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

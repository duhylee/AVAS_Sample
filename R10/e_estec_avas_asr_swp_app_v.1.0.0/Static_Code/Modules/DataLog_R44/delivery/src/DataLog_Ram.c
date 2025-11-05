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
**  SRC-MODULE: DataLog_Ram.c                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : DataLog                                                       **
**                                                                            **
**  PURPOSE   : DataLog Global Variables declaration                          **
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
** 2.0.2_HF1 30-May-2025    Hongsuk Kim   CP44STD-4469                        **
** 2.0.2     31-Mar-2025    Hongsuk Kim   CP44-14187 CP44STD-802              **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "DataLog_Ram.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define DATALOG_START_SEC_VAR_CLEARED_32
#include "MemMap.h"

/* Log data to store in non-volatile memory */
VAR(uint32, DATALOG_VAR_POWER_ON_INIT) DataLog_NvLog;

#define DATALOG_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define DATALOG_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

#if (SWP_USE_DATALOG == STD_ON)

/* Current Condition */
VAR(DataLog_SleepConditionDataType, DATALOG_VAR_POWER_ON_INIT)
DataLog_SleepConditionData = {
    DATALOG_ZERO,         /* GenericMode */
    DATALOG_ZERO,         /* ComMMode */
    DATALOG_TRUE,         /* LpAllowNvM */
    DATALOG_TRUE,         /* LpAllowRamTst */
    DATALOG_TRUE,         /* LpAllowRomTst */
    DATALOG_TRUE,         /* LpAllowIoHwAb */
    DATALOG_ECUM_STARTUP, /* EcuMMode */
};

/* Current Log Data */
VAR(DataLog_DataType, DATALOG_VAR_POWER_ON_INIT)
DataLog_Data = {
    DATALOG_SEQ_INIT,    /* SleepSequence */
    DATALOG_ZERO,        /* WakeupEvent */
    MCU_RESET_UNDEFINED, /* ResetReason */
    DATALOG_FALSE,       /* SleepOK */
    DATALOG_FALSE,       /* RunOK */
    DATALOG_FALSE,       /* ViolationGenericMode */
    DATALOG_FALSE,       /* ViolationComMMode */
    DATALOG_FALSE,       /* ViolationNvMMode */
    DATALOG_FALSE,       /* ViolationRamTstMode */
    DATALOG_FALSE,       /* ViolationRomTstMode */
    DATALOG_FALSE,       /* ViolationIoHwAbMode */
    DATALOG_FALSE,       /* ViolationEcuMMode */
};

#endif /* (SWP_USE_DATALOG == STD_ON) */

#define DATALOG_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                 **
*******************************************************************************/

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

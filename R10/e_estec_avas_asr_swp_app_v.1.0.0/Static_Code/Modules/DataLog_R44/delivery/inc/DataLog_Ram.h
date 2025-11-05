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
**  SRC-MODULE: DataLog_Ram.h                                                 **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : DataLog                                                       **
**                                                                            **
**  PURPOSE   : Header file of DataLog_Ram.c                                  **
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

#ifndef DATALOG_RAM_H
#define DATALOG_RAM_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "DataLog_Types.h"
#include "HwResource.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#define DATALOG_START_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

#if (SWP_USE_DATALOG == STD_ON)

/* Current Condition */
extern VAR(DataLog_SleepConditionDataType, DATALOG_VAR_POWER_ON_INIT) DataLog_SleepConditionData;

/* Current Log Data */
extern VAR(DataLog_DataType, DATALOG_VAR_POWER_ON_INIT) DataLog_Data;

#endif /* (SWP_USE_DATALOG == STD_ON) */

#define DATALOG_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "MemMap.h"

#define DATALOG_START_SEC_VAR_CLEARED_32
#include "MemMap.h"

/* Log data to store in non-volatile memory */
extern VAR(uint32, DATALOG_VAR_POWER_ON_INIT) DataLog_NvLog;

#define DATALOG_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#endif /* DATALOG_RAM_H */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/
